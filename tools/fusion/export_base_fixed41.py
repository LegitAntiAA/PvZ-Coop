"""Generate source FixedUpdate base-phase certificates; never admits native actors."""
import argparse
import hashlib
import json
from pathlib import Path
import re

CERTIFICATES = {0x1804cd110: ('Plant', None), 0x1805ccdf0: ('Shooter', 'Plant'),
                0x18051e0b0: ('WallNut', 'Plant'), 0x180568f60: ('Pot', 'Plant'),
                0x1806181a0: ('ScaredyShroom', 'Shooter'), 0x180574c40: ('Shulkflower', 'Shooter'),
                0x180516a30: ('CactusUmbrella', 'Plant'),0x18052c8f0: ('EmeraldUmbrella', 'Plant')}

def require(value, message):
    if not value: raise ValueError(message)

def digest(path): return hashlib.sha256(path.read_bytes()).hexdigest()

def method_block(text):
    matches = list(re.finditer(r'^Method: System.Void FixedUpdate\(\)\s*$', text, re.M))
    require(len(matches) == 1, 'Missing/ambiguous FixedUpdate ISIL')
    start = matches[0].start(); end = text.find('\nMethod:', start + 1)
    return text[start:end if end >= 0 else len(text)]

def certify_prefix(block, target):
    if target is None: return
    require('ISIL:' in block, 'ISIL body missing')
    ops = [(int(m[1]), m[2], m[3].strip()) for m in re.finditer(r'^[ \t]*(\d+) (\w+)[ \t]*(.*)$', block.split('ISIL:', 1)[1], re.M)]
    calls = [i for i, op, args in ops if op == 'Call' and args == target + '.FixedUpdate, rcx, rdx']
    require(len(calls) == 1, 'Base FixedUpdate must be called exactly once')
    before = [(i, op, args) for i, op, args in ops if i < calls[0]]
    # Only the pinned ABI prologue and IL2CPP metadata initialization may precede
    # the base phase. No instance writes, user callbacks, return or skipped base.
    for i, op, args in before:
        require(op in ('ShiftStack', 'Move', 'Compare', 'JumpIfNotEqual', 'LoadAddress', 'Call'), 'Unknown pre-base operation')
        if op == 'Call': require(args.startswith('"il2cpp_codegen_initialize_runtime_metadata",'), 'Foreign pre-base call')
        if op == 'Move' and args.startswith('['): require(args.startswith('[0x'), 'Instance write before base')
        if op == 'Compare': require(args.startswith('[0x'), 'Instance branch before base')
    last_rcx = [(i, op, args) for i, op, args in before if op in ('Move', 'LoadAddress') and args.startswith('rcx,')]
    restore = last_rcx[-1][0] if last_rcx else calls[0]
    if last_rcx:
        require(last_rcx[-1][1] == 'Move', 'Base receiver is not this')
        saved = last_rcx[-1][2].split(',', 1)[1].strip()
        require(saved in ('rbx', 'rsi', 'rdi', 'r12', 'r13', 'r14', 'r15'), 'Base receiver is not preserved this')
        captures = [(i, op, args) for i, op, args in before if op in ('Move', 'LoadAddress') and args.startswith(saved + ',')]
        require(len(captures) == 1 and captures[0][1] == 'Move' and captures[0][2] == saved + ', rcx', 'Preserved receiver was overwritten')
        for i, op, args in before:
            if op == 'JumpIfNotEqual':
                require(not (i < captures[0][0] < int(args.strip('{}'))), 'Entry this capture can be bypassed')
        require(not any(i < captures[0][0] and (op == 'Call' or (op in ('Move', 'LoadAddress') and args.startswith('rcx,'))) for i, op, args in before), 'Capture is not entry this')
    else:
        require(not any(op == 'Call' for _, op, _ in before), 'Volatile this clobbered before base')
    for i, op, args in before:
        if op == 'JumpIfNotEqual':
            jump = re.fullmatch(r'\{(\d+)\}', args)
            require(jump and i < int(jump[1]) <= restore, 'Base call/this restore bypass or pre-base loop')
    rdx = [(i, args) for i, op, args in before if op == 'Move' and args.startswith('rdx,')]
    require(rdx and rdx[-1][1] == 'rdx, 0' and all(i < rdx[-1][0] for i, op, _ in before if op == 'Call'), 'Unexpected/clobbered base MethodInfo argument')

def parse_types(text):
    result = {}
    for block in re.finditer(r'^// Namespace: ([^\n]*)\n(.*?)(?=^// Namespace: |\Z)', text, re.M | re.S):
        namespace, body = block[1].strip(), block[2]
        decl = re.search(r'^(?:(?:public|private|protected|internal|abstract|sealed|static|readonly|ref|unsafe)\s+)+class (.+?) // TypeDefIndex: \d+\s*$', body, re.M)
        if not decl: continue
        name, _, bases = decl[1].partition(' : '); key = namespace + '.' + name if namespace else name
        if key in result:
            result[key] = None  # Ambiguous dispatch stays held if an actor reaches it.
            continue
        methods = []
        for hit in re.finditer(r'^\s*// RVA: [^\n]*?VA: (0x[0-9A-Fa-f]+)(?: Slot: (\d+))?[^\n]*\n\s*([^\n]+\([^\n]*)', body, re.M):
            sig = hit[3].strip()
            if re.search(r'\bFixedUpdate\(', sig): methods.append((int(hit[1], 16), int(hit[2]) if hit[2] else None, sig))
        result[key] = (namespace, bases.split(',')[0].strip(), methods)
    return result

def effective_fixed(types, root):
    seen = set()
    while root in types:
        require(root not in seen, 'Inheritance cycle')
        if types[root] is None: return None
        seen.add(root); namespace, parent, methods = types[root]
        if methods:
            # A hidden/nonvirtual FixedUpdate may also shadow Unity dispatch.
            if len(methods) != 1 or methods[0][1] != 19 or not re.search(r'\bvoid FixedUpdate\(\)', methods[0][2]): return None
            return methods[0][0]
        root = namespace + '.' + parent if namespace and namespace + '.' + parent in types else parent
    return None

def generate(catalog, dump, isil, reference):
    spec = json.loads(reference.read_text(encoding='utf-8-sig'))
    require(spec['schema'] == 1 and spec['sourceVersion'] == '4.1', 'Unknown certificate schema/source')
    require(digest(catalog) == spec['catalogSHA256'] and digest(dump) == spec['dumpSHA256'], 'Primary input hash differs')
    require(spec['sourceBinarySHA256'] == '5b2399a1b38668cdb43a7bc0377932a1a8c19c286b9809e350a1aaa83f95d671', 'Source binary certificate differs')
    types = parse_types(dump.read_text(encoding='utf-8-sig'))
    require(len(spec['methods']) == len(CERTIFICATES), 'Certificate set differs')
    seen = set()
    for item in spec['methods']:
        va = int(item['va'], 16); require(va in CERTIFICATES and va not in seen, 'Unknown/duplicate Fixed body')
        seen.add(va); owner, target = CERTIFICATES[va]
        require(item['type'] == owner and item['slot'] == 19 and item['baseCall'] == target, 'Wrong Fixed body contract')
        require(effective_fixed(types, owner) == va, 'Dump Fixed binding differs')
        require(item['relativeISIL'] == owner + '.txt', 'Noncanonical ISIL path')
        path = isil / item['relativeISIL']; require(digest(path) == item['fileSHA256'], 'ISIL source file hash differs')
        block = method_block(path.read_text(encoding='utf-8-sig'))
        require(hashlib.sha256(block.encode()).hexdigest() == item['methodSHA256'], 'Fixed method body hash differs')
        certify_prefix(block, target)
    rows = json.loads(catalog.read_text(encoding='utf-8-sig')); bindings = []; report = []; ids = set()
    for row in rows:
        if not row['stats']['hasStats']: continue
        kind = row['id']; require(isinstance(kind, int) and 0 <= kind < 65535 and kind not in ids, 'Duplicate/invalid source ID')
        ids.add(kind); assets = row.get('assets') or {}; root = assets.get('rootClass') or {}; loader = assets.get('loader')
        fixed = effective_fixed(types, root.get('className', '')) if loader and root.get('mappingStatus') == 'sourceLoaderAndRootScriptGuidVerified_behaviorUnverified' else None
        certificate = CERTIFICATES.get(fixed, ('Held', None))[0]
        if certificate != 'Held': bindings.append((kind, certificate))
        report.append({'kind':kind, 'sourceClass':root.get('className'), 'fixedVA':hex(fixed) if fixed is not None else None, 'certificate':certificate})
    bindings.sort()
    lines = ['// Generated from pinned source4.1 root bindings and FixedUpdate bodies. Not actor admission.', '#pragma once', '#include <cstdint>', '#include <cstddef>', 'namespace LawnFusion {',
             'enum class SourceFixed41Certificate : uint8_t { Held, Plant, Shooter, WallNut, Pot, ScaredyShroom, Shulkflower, CactusUmbrella, EmeraldUmbrella };',
             'struct SourceFixed41Binding { uint16_t kind; SourceFixed41Certificate certificate; };',
             'inline constexpr SourceFixed41Binding kSourceFixed41Bindings[] = {']
    lines += ['    {' + str(kind) + ',SourceFixed41Certificate::' + cert + '},' for kind, cert in bindings]
    lines += ['};', 'constexpr SourceFixed41Certificate SourceFixed41CertificateFor(uint16_t kind) {',
              '    std::size_t first=0,last=sizeof(kSourceFixed41Bindings)/sizeof(kSourceFixed41Bindings[0]);',
              '    while(first<last){const auto middle=first+(last-first)/2;if(kSourceFixed41Bindings[middle].kind<kind)first=middle+1;else last=middle;}',
              '    return first<sizeof(kSourceFixed41Bindings)/sizeof(kSourceFixed41Bindings[0])&&kSourceFixed41Bindings[first].kind==kind?kSourceFixed41Bindings[first].certificate:SourceFixed41Certificate::Held;', '}',
              'constexpr bool SourceFixed41BloodEligible(uint16_t kind,bool sourceAdmitted) { return sourceAdmitted&&SourceFixed41CertificateFor(kind)!=SourceFixed41Certificate::Held; }',
              'constexpr bool SourceFixed41BindingsValid(){for(std::size_t i=0;i<sizeof(kSourceFixed41Bindings)/sizeof(kSourceFixed41Bindings[0]);++i)if(kSourceFixed41Bindings[i].certificate==SourceFixed41Certificate::Held||(i&&kSourceFixed41Bindings[i-1].kind>=kSourceFixed41Bindings[i].kind))return false;return true;}',
              'static_assert(SourceFixed41BindingsValid());', '}']
    return ('\n'.join(lines)+'\n').encode(), report

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--catalog', type=Path, required=True);ap.add_argument('--dump',type=Path,required=True);ap.add_argument('--isil',type=Path,required=True);ap.add_argument('--reference',type=Path,default=Path(__file__).parent/'reference/base-fixed41-4.1.json');ap.add_argument('--output',type=Path,required=True);ap.add_argument('--report',type=Path);ap.add_argument('--check',action='store_true');args=ap.parse_args()
    data,report=generate(args.catalog,args.dump,args.isil,args.reference)
    if args.check: require(args.output.read_bytes()==data,'Generated Fixed policy differs')
    else: args.output.parent.mkdir(parents=True,exist_ok=True);args.output.write_bytes(data)
    if args.report: args.report.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(json.dumps({'sourceRows':len(report),'certifiedSourceRows':sum(x['certificate']!='Held' for x in report),'nativeActorsAdmitted':0,'outputSHA256':hashlib.sha256(data).hexdigest()}))
if __name__=='__main__':main()
