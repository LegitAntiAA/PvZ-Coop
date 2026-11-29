"""Source-scoped controller projection and audited Unity missing-target bindings."""
import hashlib
import json
from pathlib import Path
import re
import zlib
import struct


def pea0_external_ui_closure(audit, source, assets, read, dump, metadata, by_va):
    """Admit only the reviewed ordinary Pea0 empty HUD registry boundary.

    The delegate is unreachable; this does not approve any Func target.
    Material/runtime leaves are finite caller/body/VA identities, not a name
    pattern which could automatically admit new source code.
    """
    from export_animation import documents, field, reference
    scope = audit.get('ordinaryPea0Ui')
    if scope is None: return {}, set(), None
    report = json.loads(source('uiReport'))
    contract = json.loads(source('closureContract'))
    allowed_roots={0:'PeaShooter',902:'UltimateTorch'}
    binding=audit['runtimeClassBinding'];class_name=allowed_roots.get(binding['kind'])
    family=None
    if class_name is None and audit.get('reviewedEmptyHudFamily'):
        family=json.loads(source('emptyHudFamily'))
        if family.get('schema')!=1 or family['runtimeClassBinding']!=binding or family['sourcePrefabSha256']!=audit['sourcePrefabSha256']:
            raise ValueError('reviewed empty-HUD family identity differs')
        class_name=binding['className']

    if class_name is None or binding!={'kind':binding['kind'],'className':class_name} or scope!={'kind':binding['kind'],'className':class_name,'initialRegisteredTargets':[],'parentField':'UIParent'}:
        raise ValueError('ordinary Pea0 UI scope differs')
    if contract['sourcePrefabSha256'] != audit['sourcePrefabSha256'] or contract['profile'] != 'ordinary-default-'+class_name+'-4.1':
        raise ValueError('ordinary Pea0 closure profile differs')
    if report['delegateContract']['pea0StartupRegisteredFuncTargets'] or not report['delegateContract']['allDirectCallersSpecializedOnAfterInitText']:
        raise ValueError('Pea0 registry is not proven empty')
    for row in report['sourceAssetProofs']:
        relative = Path(row['sourceRelative'])
        if relative.is_absolute() or '..' in relative.parts or hashlib.sha256((assets / relative).read_bytes()).hexdigest() != row['sha256']:
            raise ValueError('source UI asset hash differs')
    for row in report['primaryResponses']:
        name = Path(row['repoPath']).name
        if hashlib.sha256(source('ui-' + name)).hexdigest() != row['sha256']:
            raise ValueError('source UI primary response differs')
    refs = json.loads(source('uiMetadata'))
    for row in refs:
        if not any(all(actual.get(k) == v for k, v in row.items() if k != 'group') for actual in metadata[row['group']]):
            raise ValueError('source UI metadata identity differs')
    hud = assets / 'Resources/Image/HealthIcon/HealthHUD.prefab'
    docs = documents(read(hud)); by_id = {i: (k, text) for k, i, text in docs}
    counts = {str(k): sum(dk == k for dk, _, _ in docs) for k, _, _ in docs}
    if len(docs) != 41 or counts != report['healthHud']['classCounts'] or any(k in (95, 212, 1001) for k, _, _ in docs):
        raise ValueError('HealthHUD ownership/class boundary differs')
    guids = {}
    for relative in ('Scripts/Assembly-CSharp/HealthSlider.cs.meta', 'Plugins/UnityEngine.UI.dll.meta', 'Plugins/Unity.TextMeshPro.dll.meta'):
        guids[relative] = re.search(r'^guid: ([a-f0-9]{32})$', read(assets / relative), re.M)[1]
    slider = []
    for kind, ident, text in docs:
        if kind == 114:
            guid = re.search(r'guid: ([a-f0-9]{32})', field(text, 'm_Script', ''))
            if not guid or guid[1] not in guids.values(): raise ValueError('unproved HealthHUD behaviour')
            if guid[1] == guids['Scripts/Assembly-CSharp/HealthSlider.cs.meta']: slider.append(text)
    if len(slider) != 1 or field(slider[0], 'registedTexts') is not None:
        raise ValueError('HealthHUD registry/owner differs')
    for name, row in report['healthHud']['typedFieldReferences'].items():
        ident = reference(slider[0], name)
        if ident != row['serializedLocalFileId'] or ident not in by_id or by_id[ident][0] != row['classId']:
            raise ValueError('HealthHUD receiver is not local: ' + name)
        declared = row['declaredTypeFromDump'].split('.')[-1]
        if not re.search(r'public ' + re.escape(declared) + r' ' + re.escape(name) + r'; // 0x[0-9A-F]+', dump):
            raise ValueError('HealthHUD declared receiver type differs')
    if not re.search(r'private readonly Dictionary<TextMeshProUGUI, Func<string>> registedTexts; // 0x88', dump) or not re.search(r'public Transform UIParent; // 0x2E8', dump):
        raise ValueError('source UI registry/parent layout differs')
    bodies = {row['method']: body for row, body in by_va.values()}
    ctor = bodies['HealthSlider$$.ctor']['decompiled_code']
    init = bodies['Plant$$InitText']['decompiled_code']
    if not all(s in ctor for s in ('thunk_FUN_180310850(DAT_18353b0c0)', 'FUN_181491ea0(uVar1,DAT_1835242c8)', '*(undefined8 *)(param_1 + 0x88) = uVar1;')):
        raise ValueError('HealthHUD fresh registry construction differs')
    if not all(s in init for s in ('FUN_180cc7ec0(DAT_1834c8e18,DAT_1834d19e0)', 'FUN_180c9b560(uVar2,DAT_183531ce8)', 'param_1[0x10] = lVar3;', 'FUN_1827e5e20(lVar3,*(undefined8 *)(param_1[6] + 0x2e8),0,0)')):
        raise ValueError('HealthHUD is not parented outside plant Animator')
    xrefs = json.loads(source('ui-registertext-xrefs.raw.json'))
    callers = json.loads(source('uiCallers'))
    calls = [r for r in xrefs['references'] if r['type'] == 'UNCONDITIONAL_CALL']
    if xrefs['offset'] != 0 or xrefs['total'] != 58 or xrefs['count'] != 58 or len(xrefs['references']) != 58 or len(calls) != 54 or len(callers) != 54:
        raise ValueError('RegisterText caller closure is incomplete')
    chain = {Path(r['path']).stem for r in audit['scriptChain']}
    for call in calls:
        joined = [r for r in callers if r['from_address'] == call['from_address'] and r['from_function'] == call['from_function']]
        if len(joined) != 1: raise ValueError('RegisterText caller join differs')
        va = int(call['from_function'].removeprefix('FUN_'), 16)
        names = [r['Name'] for r in metadata['ScriptMethod'] if r['Address'] + int(audit['imageBase'], 16) == va]
        if names != joined[0]['sourceNames'] or not names or any(not n.endswith('$$OnAfterInitText') or n.split('$$')[0] in chain for n in names):
            raise ValueError('ordinary Pea0 may register a delegate')
    aliases = {name: body for row, body in by_va.values() for name in [row['method']] + row.get('aliases', [])}
    hook = aliases.get('Plant$$OnAfterInitText')
    if hook is None or hook.get('callees') or not re.fullmatch(r'\s*void FUN_1803ed8e0\(void\)\s*\{\s*return;\s*\}\s*', hook['decompiled_code']):
        raise ValueError('Pea0 OnAfterInitText is not empty')
    hashes = {row['method']: hashlib.sha256(body['decompiled_code'].encode()).hexdigest() for row, body in by_va.values()}
    if hashes != contract['methodCodeHashes']:
        raise ValueError('ordinary Pea0 closure body set differs')
    if family is not None:
        base_raw=source('baseClosureContract');base=json.loads(base_raw)
        if family['baseClosureSha256']!=hashlib.sha256(base_raw).hexdigest() or family['methodCodeHashes']!=hashes:
            raise ValueError('reviewed empty-HUD shared body proof differs')
        safe={0x180365650,0x180310b60,0x1803662d0,0x180366530,0x180366520,0x1827cfdd0,0x1827e5260,0x181687cc0,0x1827cf1c0,0x1827d82a0,0x18289ecd0,0x18031b4a0}
        known={int(r['address'],16):r for r in base['leaves']}
        for leaf in contract['leaves']:
            va=int(leaf['address'],16);prior=known.get(va)
            if prior is None or leaf['rawName']!=prior['rawName'] or leaf['sharedMethodAliases']!=prior['sharedMethodAliases']:
                raise ValueError('empty-HUD family has unreviewed leaf identity')
            for caller in leaf['callers']:
                shared=base['methodCodeHashes'].get(caller)==hashes.get(caller)
                if not shared and va not in safe:raise ValueError('new startup body has unreviewed hierarchy capability')

    leaves = {}
    for leaf in contract['leaves']:
        va = int(leaf['address'], 16)
        if [m['Name'] for m in metadata['ScriptMethod'] if m['Address'] + int(audit['imageBase'], 16) == va] != leaf['sharedMethodAliases']:
            raise ValueError('scoped shared leaf identity differs')
        if leaf['method'] is not None and not any(m['Name'] == leaf['method'] and m['Address'] + int(audit['imageBase'], 16) == va for m in metadata['ScriptMethod']):
            raise ValueError('scoped leaf RVA identity differs')
        if not leaf['callers'] or any(c not in hashes for c in leaf['callers']): raise ValueError('scoped leaf caller differs')
        for caller in leaf['callers']:
            if not any(int(c['address'], 16) == va and c['name'] == leaf['rawName'] for c in bodies[caller]['callees']):
                raise ValueError('scoped leaf is absent from primary caller')
            if leaf['method'] and re.search(r'Instantiate|SetParent', leaf['method']) and caller != 'Plant$$InitText':
                raise ValueError('hierarchy mutation escaped external HUD factory')
            leaves[(caller, va)] = leaf
    indirect = {'HealthSlider$$UpdateText', 'HealthSlider$$set_HealthValue'}
    public = {'profile': contract['profile'], 'initialRegisteredTargets': [], 'parent': 'Board.UIParent',
              'healthHudSha256': hashlib.sha256(hud.read_bytes()).hexdigest(), 'completeRegistrationCallers': 54,
              'scope': 'ordinary default Pea0 startup only; external HealthHUD receivers and zero-entry delegate loop; no arbitrary Func target admitted' if class_name=='PeaShooter' else 'ordinary default UltimateTorch startup only; same external HealthHUD and inherited empty registration hook; no arbitrary Func target admitted' if class_name=='UltimateTorch' else 'reviewed source startup family; exact inherited empty HUD registration hook; new bodies restricted to already-reviewed non-hierarchy primitives'}
    return leaves, indirect, public


def reviewed_startup_leaf_closure(audit,source,metadata,by_va):
    if not audit.get('reuseReviewedLeaves'):return {}
    if audit['runtimeClassBinding']!={'kind':105,'className':'Bullet_fireCherry'}:raise ValueError('unreviewed startup leaf root')
    contract=json.loads(source('startupClosure'));base=json.loads(source('baseClosureContract'))
    hashes={r['method']:hashlib.sha256(b['decompiled_code'].encode()).hexdigest()for r,b in by_va.values()}
    if contract['sourcePrefabSha256']!=audit['sourcePrefabSha256']or hashes!=contract['methodCodeHashes']:raise ValueError('startup shared leaf body set differs')
    safe={0x180365650,0x180310b60,0x1803662d0,0x180366530,0x180366520,0x1827cfdd0,0x1827e5260,0x181687cc0,0x1827cf1c0}
    result={}
    for leaf in contract['leaves']:
        va=int(leaf['address'],16);prior=next((r for r in base['leaves']if int(r['address'],16)==va),None)
        if va not in safe or prior is None or leaf['rawName']!=prior['rawName']or leaf['sharedMethodAliases']!=prior['sharedMethodAliases']:raise ValueError('unreviewed startup leaf identity')
        actual=[r['Name']for r in metadata['ScriptMethod']if r['Address']+0x180000000==va]
        if actual!=leaf['sharedMethodAliases']:raise ValueError('startup leaf metadata differs')
        for caller in leaf['callers']:
            body=next((b for r,b in by_va.values()if r['method']==caller),None)
            if body is None or not any(int(c['address'],16)==va and c['name']==leaf['rawName']for c in body['callees']):raise ValueError('startup leaf caller differs')
            result[(caller,va)]=leaf
    return result


def snow_startup_closure(audit, source, assets, read, dump, metadata, by_va):
    """Finite source Snow startup; owned health UI and typed data capabilities."""
    if not audit.get('source41Snow3Startup') and not audit.get('source41Doll3Startup') and not audit.get('source41Nut3Startup'):
        return {}, set(), None
    binding = audit['runtimeClassBinding']
    names = {55: 'SnowNormalZombie', 84: 'SnowNormalZombie', 85: 'SnowBucketZombie'}
    if audit.get("source41Doll3Startup"):
        exact={21: ('Resources/zombies/_prefab/DollDiamond.prefab', '67d24ffb3949061d48ecaa6563c291d82044824599c508e39639f698b4835691'), 22: ('Resources/zombies/_prefab/DollGold.prefab', '6c3e641f888613bfb3fc6709a0e68c3adcc967f5d19ee151c2880c0f6e56bbe9'), 23: ('Resources/zombies/_prefab/DollSilver.prefab', '32c5f533e16d10a4504f7433facdf6d7a9e95625d13e065909eb8e2c56812ed5')}
        if binding!={"kind":binding["kind"],"className":"DollZombie"} or exact.get(binding["kind"])!=(audit["sourcePrefab"],audit["sourcePrefabSha256"]) or hashlib.sha256(source("snowContract")).hexdigest()!="1376ef1997d14c47d84e548dbd8099bb3e2492df6387918bf904d5d320930b68":
            raise ValueError("unreviewed Doll3 root/shared startup contract")
        names={k:"DollZombie" for k in exact}
    if audit.get('source41Nut3Startup'):
        exact={103: ('WallNutZombie', 'Resources/zombies/_prefab/WallNutZombie.prefab', '153c5bdb96f4ef2722b0c7711af772611c67b3c536cab054609a72b7df02bf07'), 106: ('BucketNutZ', 'Resources/zombies/_prefab/BucketNutZombie.prefab', 'a2a212973b9a6b6c498ec81ecf1061e60b66d310ce578fca643fed6a0e6e38ff'), 107: ('CherryNutZ', 'Resources/zombies/_prefab/CherryNutZombie.prefab', 'af63daed5f790e1dc006fb605dd33a7d4992657eb5d3495faff4791cd8d0c2bc')}
        if exact.get(binding['kind'])!=(binding['className'],audit['sourcePrefab'],audit['sourcePrefabSha256']):
            raise ValueError('unreviewed source41 Nut3 root')
        names={k:v[0] for k,v in exact.items()}
    if binding != {'kind': binding['kind'], 'className': names.get(binding['kind'])}:
        raise ValueError('unreviewed Snow startup root')
    contract = json.loads(source('snowContract'))
    nut_leaves=set()
    if audit.get('source41Nut3Startup'):
        row,body=by_va.get(0x180701660,(None,None))
        if row is None or row['method']!='WallNutZombie$$Awake' or hashlib.sha256(body['decompiled_code'].encode()).hexdigest()!='0c971f4c7090327368e679064156d63e608601e97e71bac733b483ef054a8853' or {int(c['address'],16) for c in body['callees']}!={0x1803662d0,0x180366530,0x180703d60,0x180c33610,0x1827d82a0,0x18031b4a0,0x180365650}:
            raise ValueError('source41 Nut3 renderer-only Awake differs')
        if not any(m['Address']+0x180000000==0x1834d3f00 and m['Name']=='Method$UnityEngine.GameObject.GetComponent<SpriteRenderer>()' for m in metadata['ScriptMetadataMethod']):
            raise ValueError('source41 Nut3 existing SpriteRenderer getter identity differs')
        raw=source('sourceBinary');ctor=json.loads(source('nutCtor'))
        if hashlib.sha256(raw).hexdigest()!='5b2399a1b38668cdb43a7bc0377932a1a8c19c286b9809e350a1aaa83f95d671' or ctor.get('profile')!='source41-nut3-existing-renderer-reference-and-finite-constructor-tail' or ctor.get('bytes')!='33d2e9899c0200' or ctor.get('targetVA')!='0x1806a2d00':
            raise ValueError('source41 Nut3 constructor certificate differs')
        pe=struct.unpack_from('<I',raw,60)[0];n=struct.unpack_from('<H',raw,pe+6)[0];size=struct.unpack_from('<H',raw,pe+20)[0];code=None
        for i in range(n):
            off=pe+24+size+i*40;vs,va,sz,ptr=struct.unpack_from('<IIII',raw,off+8)
            if va<=0x679070<va+max(vs,sz):code=raw[ptr+0x679070-va:ptr+0x679070-va+7];break
        if code!=bytes.fromhex('33d2e9899c0200') or 0x180679070+7+struct.unpack_from('<i',code,3)[0]!=0x1806a2d00:
            raise ValueError('source41 Nut3 actual constructor tail bytes/target differ')
        for name,va in [('BucketNutZ$$.ctor',0x180679070),('CherryNutZ$$.ctor',0x180679070),('WallNutZombie$$.ctor',0x1806a2d00)]:
            if not any(m['Address']+0x180000000==va and m['Name']==name for m in metadata['ScriptMethod']):
                raise ValueError('source41 Nut3 constructor RVA identity differs')
        nut_leaves={(row['method'],int(c['address'],16)):{'scope':'exact existing SpriteRenderer getter/store and runtime leaves'} for c in body['callees'] if int(c['address'],16)!=0x180703d60}
    hashes = {r['method']: hashlib.sha256(b['decompiled_code'].encode()).hexdigest() for r, b in by_va.values() if not(audit.get('source41Nut3Startup') and r['method']=='WallNutZombie$$Awake')}

    if contract.get('schema') != 1 or contract.get('profile') != 'source41-Snow3-fixed-health-ui-and-data-only-classification' or hashes != contract['methodCodeHashes']:
        raise ValueError('Snow exact startup body closure differs')
    bodies = {r['method']: b for r, b in by_va.values()}
    def code(va):
        if va not in by_va:
            raise ValueError('Snow capability body missing')
        return by_va[va][1]['decompiled_code']
    def marker(va, text, group):
        if not any(r['Address'] + 0x180000000 == va and r.get('Name', r.get('Value')) == text for r in metadata[group]):
            raise ValueError('Snow capability metadata identity differs')
    marker(0x1834d12c8, 'health', 'ScriptString')
    marker(0x183506b20, 'UnityEngine.GameObject_TypeInfo', 'ScriptMetadata')
    marker(0x1834cd8f0, 'Method$UnityEngine.GameObject.AddComponent<TextMeshPro>()', 'ScriptMetadataMethod')
    marker(0x1834d46e8, 'Method$UnityEngine.GameObject.GetComponent<TextMeshPro>()', 'ScriptMetadataMethod')
    if not all(s in code(0x18070bf10) for s in ('FUN_1827d3cd0(lVar3,param_2,0)', 'FUN_1827d4060(lVar3,0)', 'FUN_1827cfdd0(param_1,0)', 'FUN_1827e7270(lVar4,uVar5,0)', 'FUN_180c32c10(lVar3,DAT_1834cd8f0)')) or not all(s in code(0x18070ca80) for s in ('FUN_18070bf10(param_1,DAT_1834d12c8,100,0)', 'FUN_180c33610(lVar1,DAT_1834d46e8)', '*(undefined8 *)(param_1 + 0x198) = uVar2')):
        raise ValueError('Snow health child/root/receiver ownership differs')
    layout = source('typeLayout').decode('utf-8-sig')
    table = re.search(r'struct TMPro_TextMeshPro_VTable\s*\{(.*?)\};', layout, re.S)
    if not table:
        raise ValueError('Snow owned health receiver vtable missing')
    slots = []
    for slot, name, va in [(23, 'set_color', 0x1826713b0), (65, 'get_text', 0x182670ce0), (66, 'set_text', 0x182672620)]:
        if not re.search(r'VirtualInvokeData _' + str(slot) + '_' + name + ';', table[1]) or not any(r['Address'] + 0x180000000 == va and r['Name'] == 'TMPro.TMP_Text$$' + name for r in metadata['ScriptMethod']) or not re.search(r'VA: 0x' + format(va, 'X') + r' Slot: ' + str(slot) + r'\n\s*[^\n]*\b' + name + r'\(', dump):
            raise ValueError('Snow owned TMP slot/target differs')
        slots.append({'slot': slot, 'method': name, 'address': hex(va)})
    for name, relative in [('dataScript', 'ZombieDataAsset.cs'), ('travelScript', 'TravelMgr.cs')]:
        if source(name) != (assets / 'Scripts/Assembly-CSharp' / relative).read_bytes():
            raise ValueError('Snow data/holder script is not actual source')
    data = source('dataScript').decode('utf-8-sig')
    travel = source('travelScript').decode('utf-8-sig')
    if not re.search(r'class ZombieDataAsset : ScriptableObject', data) or re.search(r'\b(?:GameObject|Transform|Action|Func|Awake|OnEnable)\b', data) or re.search(r'\bvoid\s+(?:Awake|OnEnable|Start)\s*\(', travel):
        raise ValueError('Snow classification/holder has actor callbacks')
    data_assets=json.loads(source('dataAssets'))
    actual={p.relative_to(assets).as_posix().casefold()for p in (assets/'Resources/Data/Zombies').glob('*.asset')}
    if len(data_assets)!=240 or actual!={r['path'].casefold()for r in data_assets}:
        raise ValueError('Snow classification source asset set differs')
    for row in data_assets:
        path=assets/row['path'];raw=path.read_bytes()
        if hashlib.sha256(raw).hexdigest()!=row['sha256']or row['scriptGUID']!='3b67e3221c6d3ff7dae98f2cfeb236c5'or 'guid: '+row['scriptGUID']not in raw.decode('utf-8-sig'):
            raise ValueError('Snow classification concrete source element differs')
    # Global TravelMgr lazy construction is separate from the actor subtree.
    marker(0x1834d00f0, 'Method$Unity.VisualScripting.ComponentHolderProtocol.AddComponent<TravelMgr>()', 'ScriptMetadataMethod')
    marker(0x1834cfec8, 'Method$Unity.VisualScripting.ComponentHolderProtocol.AddComponent<SortingGroup>()', 'ScriptMetadataMethod')
    if not all(s in code(0x180777020) for s in ('FUN_180bc6860(**(undefined8 **)(DAT_183506760 + 0xb8),DAT_1834d00f0)', '(DAT_1834febe8 + 0xb8) + 0x20')):
        raise ValueError('Snow global data holder receiver differs')
    for va, permitted in [(0x180776e90, {0x1803662d0, 0x180310b60, 0x180724010, 0x181687cc0, 0x180365650, 0x1827cf1c0}),
                          (0x180724010, {0x1803662d0, 0x180310b60, 0x181687cc0, 0x181446510, 0x180365650, 0x1803ed8e0})]:
        if any(int(c['address'], 16) not in permitted for c in by_va[va][1]['callees']):
            raise ValueError('Snow data holder constructor gained capability')
    refs = json.loads(source('classificationMetadata'))
    for row in refs:
        if row['record'] not in metadata[row['group']]:
            raise ValueError('Snow classification typed metadata differs')
    for va, text, group in [(0x1834d28f8, 'Method$UnityEngine.Resources.LoadAll<ZombieDataAsset>()', 'ScriptMetadataMethod'),
                            (0x1834f4c60, 'System.Collections.Generic.IEnumerable<ZombieDataAsset>_TypeInfo', 'ScriptMetadata'),
                            (0x1834fa360, 'System.Collections.Generic.IEnumerator<ZombieDataAsset>_TypeInfo', 'ScriptMetadata'),
                            (0x1834f3be0, 'System.Collections.Generic.IEnumerable<string>_TypeInfo', 'ScriptMetadata'),
                            (0x1834f9160, 'System.Collections.Generic.IEnumerator<string>_TypeInfo', 'ScriptMetadata'),
                            (0x183513568, 'Method$System.Linq.Enumerable.OrderBy<ZombieDataAsset, int>()', 'ScriptMetadataMethod'),
                            (0x1835286e0, 'Method$System.Linq.Enumerable.Where<ZombieDataAsset>()', 'ScriptMetadataMethod')]:
        marker(va, text, group)
    for pointer, target in [(0x1835046c8, 0x1807277f0), (0x183504788, 0x180727810), (0x183504848, 0x1807277f0)]:
        if not any(r['Address'] + 0x180000000 == pointer and r['MethodAddress'] + 0x180000000 == target for r in metadata['ScriptMetadataMethod']):
            raise ValueError('Snow classification predicate target differs')
        if target not in by_va:
            raise ValueError('Snow classification predicate body missing')
    for va in (0x1807277f0, 0x180727810, 0x1807278c0, 0x180712920):
        if re.search(r'Instantiate|SetParent|AddComponent|code \*', code(va)):
            raise ValueError('Snow predicate gained hierarchy capability')
    leaves = {}
    # Finite VA identities reviewed with this exact source body set. The
    # caller/alias join below still rejects any additional or rebound call.
    allowed = {0x1803656d0,0x1803662d0,0x1803664f0,0x180366520,0x180366530,0x180bc7aa0,0x1819b1a00,0x181b9e4a0,0x182796700,0x1827cfdd0,0x1827d4c50,0x1827d4d80,0x1827d8100,0x1827e51c0,0x18031b4a0,0x180365650,0x180310b60,0x1803662f0,0x180002f10,0x1803ed8e0,0x180c33ed0,0x18154ea60,0x1817c03d0,0x1819b7100,0x1827b5460,0x1827d8090,0x180df51f0,0x180df57b0,0x180df5ca0,0x181687cc0,0x181838fd0,0x1827cfd90,0x1827e5260,0x1827e6570,0x18147d7e0,0x1827aadf0,0x1827b51d0,0x1827b5340,0x180954bd0,0x181446510,0x1827cf1c0,0x1827d82a0,0x1827e0400,0x180bc8140,0x180be3640,0x180bea720,0x181481a70,0x1816ecf80,0x1817296a0,0x182796640,0x180365690,0x181455010,0x181547790,0x1817188f0,0x1819aeaa0,0x181b85ab0,0x181b99fb0,0x181b9c560,0x18031b3c0,0x180c33610,0x1827d3ab0,0x1819b09d0,0x1827d3440,0x1819aec40,0x1827cf580,0x1827e6be0,0x18282ae70,0x181474000,0x1819b1720,0x1819b1cb0,0x1827d3f00,0x18031bcc0,0x180365670,0x180365f00,0x18147d680,0x181492820,0x18182bb50,0x181729ba0,0x18172a670,0x180bc6860,0x180c32c10,0x182630b80,0x1826711c0,0x1826719c0,0x182671af0,0x1827b6930,0x1827d3cd0,0x1827d4060,0x1827dd010,0x1827e7270,0x1827e7380,0x182803af0,0x182803b40,0x182803bd0,0x1816f2260,0x181715e20,0x1817cc9c0,0x1814817e0,0x180002fe0,0x1800034e0,0x1802f6340,0x18072e1f0,0x18072e260,0x180bee9b0,0x180bfc720,0x180c689b0,0x180cc7e30,0x180ce7990,0x181473fd0,0x1814740c0,0x1816ed890,0x181713e70,0x1819ae170,0x181b5ded0,0x181b99dd0}
    for leaf in contract['leaves']:
        va = int(leaf['address'], 16)
        aliases = [r['Name'] for r in metadata['ScriptMethod'] if r['Address'] + 0x180000000 == va]
        if va not in allowed or aliases != leaf['sharedMethodAliases']:
            raise ValueError('Snow unreviewed leaf capability')
        for caller in leaf['callers']:
            if caller not in bodies or not any(int(c['address'], 16) == va and c['name'] == leaf['rawName'] for c in bodies[caller]['callees']):
                raise ValueError('Snow leaf caller differs')
            if va in (0x1800034e0, 0x1802f6340) and caller != 'TypeConfiguration$$EnsureZombiesLoaded':
                raise ValueError('Snow data interface escaped typed classification')
            if va == 0x180bc6860 and caller not in ('Zombie$$GetHealth', 'TravelMgr$$get_Instance'):
                raise ValueError('Snow component holder escaped owned receiver')
            if va in (0x180c32c10, 0x1827d3cd0, 0x1827e7270) and caller != 'Zombie$$GetHealth':
                raise ValueError('Snow health factory escaped owned subtree')
            leaves[(caller, va)] = leaf
    leaves.update(nut_leaves)
    public = {
        'profile': contract['profile'], 'healthSubtree': 'health directly under actor root; only typed TMP/SortingGroup/RectTransform receivers',
        'healthSlots': slots, 'classification': 'source ZombieDataAsset/string enumerations and enum dictionaries; exact typed selectors only',
        'scope': ('same pinned Zombie/Entity startup with fixed health UI and typed classification; cannot materialize absent body or nested-Animator targets outside that owned health subtree; no arbitrary data/delegate/foreign actor dispatch admitted' if audit.get('source41Doll3Startup') else 'covered constructors/Awake/Start and owned health initialization may create health UI and global TravelMgr data holder; cannot create Zombie_body/FlagHand or LoseCone; no arbitrary data/delegate/foreign actor dispatch admitted'),
        'limits': 'not a port of source health UI; native UI is reused; external game-event/Travel lifecycle callbacks beyond this covered startup are not admitted'}
    if audit.get('source41Nut3Startup'):public['sourceNut3']={'rendererOnlyAwakeSha256':'0c971f4c7090327368e679064156d63e608601e97e71bac733b483ef054a8853','constructorTailBytes':'33d2e9899c0200','constructorTailVA':'0x180679070','baseConstructorVA':'0x1806a2d00','sourceBinarySha256':'5b2399a1b38668cdb43a7bc0377932a1a8c19c286b9809e350a1aaa83f95d671'}
    return leaves, {'Zombie$$GetHealth', 'Zombie$$UpdateHealthText', 'TypeConfiguration$$EnsureZombiesLoaded'}, public



def hierarchy_audit_v2(path, assets, prefab, read, audit):
    """Fail closed on a source-identified, transitively closed startup graph.

    Local input locations are consumed by the verifier and are never emitted.
    Schema 1 remains handled by the original verifier below.
    """
    cache = {}
    def source(name):
        if name not in cache:
            row = audit['inputs'][name]
            p = Path(row['path'])
            if not p.is_absolute(): p = path.parent / p
            raw = p.read_bytes()
            if hashlib.sha256(raw).hexdigest() != row['sha256']:
                raise ValueError('source hierarchy input hash differs: ' + name)
            cache[name] = raw
        return cache[name]
    def address(value):
        return int(str(value).removeprefix('0x'), 16)
    if audit['sourcePrefab'] != prefab.relative_to(assets).as_posix() or audit['sourcePrefabSha256'] != hashlib.sha256(prefab.read_bytes()).hexdigest():
        raise ValueError('source hierarchy audit prefab differs')
    scripts = audit['scriptChain']
    binding = audit['runtimeClassBinding']
    def runtime_binding(row):
        loader=row.get('assets',{}).get('loader',{})
        if audit.get('source41Snow3Startup') or audit.get('source41Doll3Startup') or audit.get('source41Nut3Startup'):
            candidates=loader.get('exportedCandidates',[])
            if row['id'] not in ((103,106,107)if audit.get('source41Nut3Startup')else(21,22,23)if audit.get('source41Doll3Startup')else(55,84,85)) or len(candidates)!=1:return {}
            return {'prefab':candidates[0]['path'],'sha256':candidates[0]['sha256']}
        return loader.get('runtime',{})
    matches = [r for r in json.loads(source('catalog')) if r['id'] == binding['kind'] and
               r.get('assets', {}).get('rootClass', {}).get('className') == binding['className'] and
               runtime_binding(r).get('prefab') == audit['sourcePrefab'] and
               runtime_binding(r).get('sha256') == audit['sourcePrefabSha256']]
    if len(matches) != 1 or not scripts or Path(scripts[0]['path']).stem != binding['className']:
        raise ValueError('source hierarchy leaf differs from runtime prefab binding')
    root = matches[0]['assets']['rootClass']
    if scripts[0]['path'] != root['script']:
        raise ValueError('source root script differs')
    prefab_text = read(prefab)
    component = re.search(r'^--- !u!114 &' + str(root['componentFileId']) + r'\n(.*?)(?=^--- !u!|\Z)', prefab_text, re.M | re.S)
    if not component or not re.search(r'm_GameObject: \{fileID: ' + str(root['rootGameObjectFileId']) + r'\}', component[1]) or not re.search(r'm_Script: \{fileID: 11500000, guid: ' + root['scriptGuid'] + r',', component[1]):
        raise ValueError('source runtime root component differs')
    dump = source('dump').decode('utf-8-sig')
    metadata = json.loads(source('methodMap'))
    method_map = metadata['ScriptMethod']
    image_base = address(audit['imageBase'])
    classes = {}
    required = set()
    for index, row in enumerate(scripts):
        relative = Path(row['path'])
        if relative.is_absolute() or '..' in relative.parts:
            raise ValueError('source hierarchy script path is not logical')
        p = assets / row['path']; text = read(p); name = p.stem
        if hashlib.sha256(p.read_bytes()).hexdigest() != row['sha256']:
            raise ValueError('source hierarchy script hash differs')
        parent = Path(scripts[index + 1]['path']).stem if index + 1 < len(scripts) else 'MonoBehaviour'
        if not re.search(r'public class ' + re.escape(name) + r'\s*:\s*' + re.escape(parent) + r'\b', text):
            raise ValueError('source hierarchy inheritance chain differs')
        cls = re.search(r'^public class ' + re.escape(name) + r'\s*:\s*' + re.escape(parent) + r'\b[^\n]*\n\{\n(.*?)^\}', dump, re.M | re.S)
        if not cls: raise ValueError('source dump inheritance differs')
        classes[name] = cls[1]
        for startup in ('Awake', 'Start', 'OnEnable'):
            if re.search(r'\bvoid\s+' + startup + r'\s*\(', text): required.add(name + '$$' + startup)
    methods = audit['methods']
    by_va = {}
    for row in methods:
        va = address(row['address'])
        evidence = json.loads(source(row['primary']))
        bodies = evidence.get('functions', evidence)
        body = next((b for a, b in bodies.items() if address(a) == va), None)
        if body is None or body.get('entry_point') is None or address(body['entry_point']) != va or body.get('name') != 'FUN_' + format(va, 'x') or hashlib.sha256(body['decompiled_code'].encode()).hexdigest() != row['codeSha256']:
            raise ValueError('source startup method body differs')
        if body.get('callee_count') != len(body.get('callees', [])):
            raise ValueError('incomplete source startup callees')
        direct = set(re.findall(r'\b((?:thunk_)?FUN_[0-9a-f]+|il2cpp_[A-Za-z0-9_]+)\s*\(', body['decompiled_code']))
        direct.discard(body['name'])
        if not direct.issubset({c['name'] for c in body.get('callees', [])}):
            raise ValueError('source direct call is absent from callee metadata')
        for qualified in [row['method']] + row.get('aliases', []):
            if not any(m['Name'] == qualified and image_base + m['Address'] == va for m in method_map):
                raise ValueError('source startup method RVA identity differs: ' + qualified)
            owner, name = qualified.split('$$', 1)
            if owner in classes:
                declaration = re.search(r'// RVA: (0x[0-9A-Fa-f]+) Offset: [^\n]+ VA: (0x[0-9A-Fa-f]+)(?: Slot: (\d+))?\n\s*[^\n]*(?<![\w.])' + re.escape(name) + r'\([^\n]*\)', classes[owner])
                if not declaration or address(declaration[1]) + image_base != va or address(declaration[2]) != va:
                    raise ValueError('source dump method identity differs')
        if va in by_va: raise ValueError('duplicate source startup address')
        by_va[va] = (row, body)
    if not required.issubset({n for r in methods for n in [r['method']] + r.get('aliases', [])}):
        raise ValueError('source startup override lacks primary evidence')
    layout = source('typeLayout').decode('utf-8-sig')
    def struct_size(name):
        block = re.search(r'struct ' + name + r'\s*\{(.*?)\};', layout, re.S)
        if not block: raise ValueError('source type layout absent')
        offset = 0; alignment = 1
        for declaration in block[1].split(';'):
            declaration = declaration.strip()
            if not declaration: continue
            if '*' in declaration or declaration.startswith('Il2CppMethodPointer '): size = align = 8
            else:
                typ = declaration.split()[0]
                if typ == 'Il2CppType': size, align = struct_size(typ)
                elif typ in ('size_t',): size = align = 8
                elif typ in ('unsigned', 'uint32_t', 'int32_t'): size = align = 4
                elif typ == 'uint16_t': size = align = 2
                elif typ == 'uint8_t': size = align = 1
                else: raise ValueError('unproved source type layout')
            offset = (offset + align - 1) // align * align + size
            alignment = max(alignment, align)
        return (offset + alignment - 1) // alignment * alignment, alignment
    base = struct_size('Il2CppClass_1')[0] + 16 + struct_size('Il2CppClass_2')[0]
    stride = struct_size('VirtualInvokeData')[0]
    leaf_table = re.search(r'struct ' + re.escape(binding['className']) + r'_VTable\s*\{(.*?)\};', layout, re.S)
    if not leaf_table: raise ValueError('source leaf vtable absent')
    scoped_leaves, scoped_indirect, public_ui = pea0_external_ui_closure(audit, source, assets, read, dump, metadata, by_va)
    scoped_leaves.update(reviewed_startup_leaf_closure(audit,source,metadata,by_va))
    snow_leaves,snow_indirect,snow_public=snow_startup_closure(audit,source,assets,read,dump,metadata,by_va)
    scoped_leaves.update(snow_leaves);scoped_indirect.update(snow_indirect)
    virtual_pattern = re.compile(r'\(\*\*\(code \*\*\)\(\*param_1 \+ (0x[0-9a-f]+|[0-9]+)\)\)\(param_1,\*\(undefined8 \*\)\(\*param_1 \+ (0x[0-9a-f]+|[0-9]+)\)\);')
    resolved_sites = []
    unclosed = []
    for va, (row, body) in by_va.items():
        code = body['decompiled_code']; sites = row.get('selfVirtualSites', [])
        found = list(virtual_pattern.finditer(code))
        if len(sites) != len(found): raise ValueError('unproved source self virtual site: ' + row['method'])
        for actual, site in zip(found, sites):
            slot = site['slot']; name = site['method']
            if int(actual[1], 0) != base + slot * stride or int(actual[2], 0) != base + slot * stride + 8 or not re.search(r'VirtualInvokeData _' + str(slot) + '_' + re.escape(name) + r';', leaf_table[1]):
                raise ValueError('source virtual slot/layout differs')
            target = None
            for script in scripts:
                cls = classes[Path(script['path']).stem]
                decl = re.search(r'// RVA: 0x[0-9A-Fa-f]+ Offset: [^\n]+ VA: (0x[0-9A-Fa-f]+) Slot: ' + str(slot) + r'\n\s*[^\n]*\b' + re.escape(name) + r'\([^\n]*\)', cls)
                if decl:
                    target = (Path(script['path']).stem + '$$' + name, address(decl[1])); break
            target_va = address(site['target'])
            if target != (site['targetMethod'], target_va) or target_va not in by_va or site['targetMethod'] not in [by_va[target_va][0]['method']] + by_va[target_va][0].get('aliases', []):
                raise ValueError('source virtual resolved target differs')
            resolved_sites.append({'caller': row['method'], 'slot': slot, 'target': site['targetMethod'], 'address': hex(target_va)})
        remainder = virtual_pattern.sub('', code)
        if ('code *' in remainder and row['method'] not in scoped_indirect) or re.search(r'Instantiate|AddComponent|SetParent|set_parent|GameObject___ctor', code):
            raise ValueError('source startup has unproved hierarchy mutation/dispatch: ' + row['method'])
        for callee in body.get('callees', []):
            if address(callee['address']) not in by_va and (row['method'], address(callee['address'])) not in scoped_leaves:
                unclosed.append(row['method'] + ' -> ' + callee['name'])
        if re.search(r'Instantiate|AddComponent|SetParent|set_parent|GameObject\$\$\.ctor', row['method']):
            raise ValueError('source hierarchy mutation method is not admitted')
    if unclosed: raise ValueError('source startup callee is not closed: ' + unclosed[0])
    public = {'schema': 2, 'sourcePrefab': audit['sourcePrefab'], 'sourcePrefabSha256': audit['sourcePrefabSha256'],
              'runtimeClass': binding['className'], 'sourceKind': binding['kind'],
              'scriptChain': [{'path': r['path'], 'sha256': r['sha256']} for r in scripts],
              'inputHashes': {n: r['sha256'] for n, r in audit['inputs'].items()},
              'methods': [{'method': r['method'], 'address': r['address'], 'codeSha256': r['codeSha256']} for r in methods],
              'selfVirtualSites': resolved_sites}
    if public_ui is not None: public['ordinaryPea0Ui'] = public_ui
    if snow_public is not None: public['source41SnowStartup'] = snow_public
    return {'manifestSha256': hashlib.sha256(path.read_bytes()).hexdigest(), 'audit': public}


def hierarchy_audit(path,assets,prefab,read):
    """Validate the exact source class chain and startup bodies supplied by audit.

    This proves binding-tree stability, not particle/AI/rendering parity. No
    source component or deferred renderer is removed by this permission.
    """
    path=Path(path);raw=path.read_bytes();audit=json.loads(raw)
    if audit.get('schema')==2:return hierarchy_audit_v2(path,assets,prefab,read,audit)
    if audit.get('schema')!=1 or audit['sourcePrefab']!=prefab.relative_to(assets).as_posix() or audit['sourcePrefabSha256']!=hashlib.sha256(prefab.read_bytes()).hexdigest():
        raise ValueError('source hierarchy audit prefab differs')
    scripts=audit['scriptChain'];declarations=[]
    binding=audit['runtimeClassBinding'];catalog_path=Path(binding['path']);catalog_raw=catalog_path.read_bytes()
    if hashlib.sha256(catalog_raw).hexdigest()!=binding['sha256']:raise ValueError('source runtime class binding hash differs')
    rows=json.loads(catalog_raw)
    matches=[row for row in rows if row.get('assets',{}).get('className')==binding['className'] and
        row.get('assets',{}).get('loaderBinding',{}).get('runtime',{}).get('prefab')==audit['sourcePrefab']]
    if len(matches)!=1 or not scripts or Path(scripts[0]['path']).stem!=binding['className']:
        raise ValueError('source hierarchy leaf differs from runtime prefab binding')
    for index,row in enumerate(scripts):
        source=assets/row['path'];text=read(source)
        if hashlib.sha256(source.read_bytes()).hexdigest()!=row['sha256']:raise ValueError('source hierarchy script hash differs')
        match=re.search(r'public class (\w+)\s*:\s*(\w+)',text)
        if not match or match[1]!=source.stem:raise ValueError('source hierarchy class declaration differs')
        expected=Path(scripts[index+1]['path']).stem if index+1<len(scripts) else 'MonoBehaviour'
        if match[2]!=expected:raise ValueError('source hierarchy inheritance chain differs')
        for method in ('Awake','Start'):
            if re.search(r'\bvoid\s+'+method+r'\s*\(',text):declarations.append(source.stem+'$$'+method)
    proof=Path(audit['primaryEvidence']);primary_raw=proof.read_bytes()
    if hashlib.sha256(primary_raw).hexdigest()!=audit['primaryEvidenceSha256']:raise ValueError('source startup evidence hash differs')
    primary=json.loads(primary_raw)
    if 'content'in primary:primary=json.loads(next(x['text']for x in primary['content']if x['type']=='text'))
    methods={m['method']:m for m in audit['methods']}
    if not set(declarations).issubset(methods):raise ValueError('source Awake/Start override lacks primary evidence')
    for method,row in methods.items():
        body=primary['functions'].get(row['address'])
        if not body or body['name']!=method or hashlib.sha256(body['decompiled_code'].encode()).hexdigest()!=row['codeSha256']:
            raise ValueError('source startup method body differs')
        code=body['decompiled_code']
        if any(call in code for call in ('Instantiate','AddComponent','SetParent','set_parent','GameObject___ctor','(**(code')):
            raise ValueError('source startup has unproved hierarchy mutation/virtual dispatch')
    return {'manifestSha256':hashlib.sha256(raw).hexdigest(),'audit':audit}


def unbound_bindings(docs,nodes,clips,clip_sources,clip_roots,assets,prefab,resolve_guid,read,
                     field,required,reference,section,audit_path):
    """Absent paths are no-ops only for a complete, audited Animator subtree.

    Class/binding identity comes from Unity's serialized binding table, not an
    exporter guess about similarly named nodes. Original curves/keys survive.
    """
    audit=hierarchy_audit(audit_path,assets,prefab,read)
    prefab_text=read(prefab)
    headers=re.findall(r'^--- !u!(\d+) &(-?\d+)([^\n]*)$',prefab_text,re.M)
    if len(headers)!=len(docs) or any(t.strip()for _,_,t in headers):raise ValueError('incomplete source hierarchy documents')
    by_id={i:(k,t)for k,i,t in docs};objects={i:t for k,i,t in docs if k==1};transforms={i:t for k,i,t in docs if k==4}
    if len(by_id)!=len(docs)or len(transforms)!=len(objects)or any(k==1001 for k,_,_ in docs):raise ValueError('inherited/duplicate source hierarchy')
    for kind,ident,text in docs:
        if any(field(text,n)is not None and reference(text,n)!=0 for n in ('m_CorrespondingSourceObject','m_PrefabInstance','m_PrefabAsset')):
            raise ValueError('inherited source hierarchy is not complete')
        if kind==1:
            components=[int(v)for v in re.findall(r'component: \{fileID: (-?\d+)\}',section(text,'m_Component'))]
            if len(components)!=len(set(components))or any(c not in by_id or reference(by_id[c][1],'m_GameObject')!=ident for c in components):
                raise ValueError('source component ownership differs')
        else:
            owner=reference(text,'m_GameObject')
            if owner not in objects or not re.search(r'component: \{fileID: '+str(ident)+r'\}',section(objects[owner],'m_Component')):
                raise ValueError('source component is absent from its GameObject')
        if kind==4:
            children=[int(v)for v in re.findall(r'fileID: (-?\d+)',section(text,'m_Children'))]
            actual=[i for i,t in transforms.items()if reference(t,'m_Father')==ident]
            if sorted(children)!=sorted(actual):raise ValueError('source Transform child list differs')
    def semantic(value):
        return json.loads(value)if value.startswith('"')else value[1:-1].replace("''", "'")if value.startswith("'")else value
    def source_path(ident,ancestors=()):
        if ident in ancestors:raise ValueError('cyclic source hierarchy')
        text=transforms[ident];parent=reference(text,'m_Father');name=semantic(required(objects[reference(text,'m_GameObject')],'m_Name'))
        if '/'in name:raise ValueError('ambiguous source Transform name')
        if parent and parent not in transforms:raise ValueError('source Transform parent is absent')
        return '/'.join(filter(None,(source_path(parent,ancestors+(ident,)),name)))if parent else ''
    paths=[source_path(i)for i in transforms]
    if sorted(paths)!=sorted(n['path']for n in nodes):raise ValueError('exported source hierarchy path differs')
    duplicate_paths={p for p in paths if paths.count(p)>1}
    # Source can have repeated unanimated SpriteRenderer siblings. Preserve
    # every indexed Transform/renderer; missing-target membership needs the
    # complete multiset, not a synthetic unique hierarchy. Existing path-query
    # and curve-target ambiguity guards remain strict.
    if any(c['path']in duplicate_paths for cl in clips.values()for c in cl['curves']):
        raise ValueError('ambiguous animated source node path')
    roots={}
    for root in set(clip_roots.values()):
        if root not in paths:raise ValueError('source Animator root is absent')
        relative=[p[len(root)+1:]if root and p!=root else '' if p==root else p for p in paths if not root or p==root or p.startswith(root+'/')]
        hashes=[zlib.crc32(p.encode())for p in relative]
        if len(set(relative))!=len(set(hashes)):raise ValueError('different source paths collide in CRC32')
        roots[root]={'paths':relative,'hashes':hashes}
    records=[]
    for name,clip in clips.items():
        bindings=[];source=clip_sources[name];root=clip_roots[name]
        for block in re.split(r'\n    - serializedVersion: 2\n',section(read(source),'m_ClipBindingConstant'))[1:]:
            bindings.append((int(required(block,'path')),int(required(block,'attribute')),int(required(block,'typeID')),
                reference(block,'script'),int(required(block,'isPPtrCurve')),int(required(block,'isIntCurve')),
                int(required(block,'isSerializeReferenceCurve')),int(required(block,'customType'))))
        for index,curve in enumerate(clip['curves']):
            if curve['path']in paths:continue
            raw=curve['sourceBindingPath']
            source_path_value=semantic(raw)
            placeholder=re.fullmatch(r'path_0x([0-9A-Fa-f]{8})_[A-Za-z0-9]+',source_path_value)
            crc=int(placeholder[1],16)if placeholder else zlib.crc32(source_path_value.encode())
            attr={'position':1,'euler':4,'scale':3}.get(curve['kind'])
            expected=(crc,attr,4,0,0,0,0,4 if attr==4 else 0)
            if curve['kind']=='sprite':expected=(crc,0,212,0,1,0,0,23)
            elif curve['kind']=='float'and curve.get('classID')==1 and curve.get('attribute')=='m_IsActive':expected=(crc,zlib.crc32(b'm_IsActive'),1,0,0,0,0,0)
            elif curve['kind']=='float'and curve.get('classID')==212 and curve.get('attribute')=='m_SortingOrder':expected=(crc,zlib.crc32(b'm_SortingOrder'),212,0,0,0,0,26)
            elif curve['kind']=='float'and curve.get('classID')==212 and curve.get('attribute')=='m_Color.a' and curve.get('scriptFileId',0)==0 and audit['audit'].get('schema')==2:expected=(crc,zlib.crc32(b'm_Color.a'),212,0,0,0,0,0)
            elif attr is None:raise ValueError('unsupported absent source component binding')
            if crc in roots[root]['hashes']or bindings.count(expected)!=1:raise ValueError('absent source binding identity is not proven: '+curve['path'])
            records.append({'path':curve['path'],'sourceBindingPath':raw,'animatorRoot':root,'rawPathHash':f'0x{crc:08X}',
                'clip':name,'curveIndex':index,'curveKind':curve['kind'],'sourceClip':source.relative_to(assets).as_posix(),
                'sourceClipSha256':hashlib.sha256(source.read_bytes()).hexdigest()})
    return records,{'method':'complete audited Animator-relative source hierarchy; absent binding is a Unity no-op',
        'sourcePrefabSha256':hashlib.sha256(prefab.read_bytes()).hexdigest(),'documentCount':len(docs),
        'animatorRoots':{r:{'paths':v['paths'],'pathHashes':[f'0x{x:08X}'for x in v['hashes']]}for r,v in roots.items()},'startupHierarchyAudit':audit}
