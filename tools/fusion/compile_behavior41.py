"""Compile proven source4.1 operations to C++ callbacks; never activate actors.

No runtime interpreter. Generated functions use named typed state accessors and
finite native operations. Unknown bodies, offsets and calls remain explicit.
"""
import argparse
import collections
import hashlib
import json
import math
from pathlib import Path
import re
import struct

TYPES={'int':'std::int32_t','i32':'std::int32_t','u32':'std::uint32_t',
       'i64':'std::int64_t','u64':'std::uint64_t','f32':'float','f64':'double',
       'bool':'bool','ref':'void*','void':'void'}
MANAGED={'int':'i32','uint':'u32','long':'i64','ulong':'u64','float':'f32','double':'f64',
         'bool':'bool','byte':'u32','sbyte':'i32','short':'i32','ushort':'u32','void':'void'}
OPS={'Emit':'EmitProjectile','EmitProjectile':'EmitProjectile','Damage':'Damage','Status':'Status',
     'Produce':'Produce','Replace':'Replace','Schedule':'Schedule','SetField':'SetField','Return':'Return'}
ENTRY_HOOKS={'Awake','Start','Update','FixedUpdate','OnEnable','OnDisable','OnDestroy',
             'OnFixedUpdate','OnUpdate','TakeDamage','Die','DieEvent','DieEventMustExecute',
             'OnCreate','OnMove','OnEat','AttributeEvent','OnClicked','TryUseCard','UseItem','OnMix',
             'SetTargetByMouse','InfluenceByIceShroom','InfluenceByBigsnow','InfluenceByJalapeno',
             'OnStarUp','UpgradeEvent','Connected','DisConnected','UpdateMagnetCount',
             'OnTriggerEnter2D','OnTriggerStay2D','OnTriggerExit2D','OnCollisionEnter2D',
             'OnAfterInitText','BeforeSerialized','AfterDeserialized'}
CORE_TYPES={'Entity','Plant','Attacker','Shooter','Thrower'}

def read(p):return json.loads(p.read_text(encoding='utf-8-sig'))
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,v):p.write_text(json.dumps(v,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
def ident(v):
    value=re.sub(r'[^A-Za-z0-9_]','_',str(v))
    return ('f_'+value) if not value or value[0].isdigit() else value
def field_name(field):return ident(field['declaringType']+'__'+field['name']+'__'+str(field['offset']))
def require(ok,why):
    if not ok:raise ValueError(why)

def literal(value,kind):
    require(kind in TYPES and kind!='void','unsupported expression type '+str(kind))
    if kind=='ref':
        require(value is None or value==0,'only null reference constants are supported')
        return 'nullptr'
    if kind=='bool':
        require(type(value) is bool or type(value) is int and value in (0,1),'noncanonical bool')
        return 'true' if value else 'false'
    if kind in ('f32','f64'):
        require(type(value) in (float,int) and math.isfinite(value),'nonfinite/invalid float')
        text=repr(float(value));return text+('f' if kind=='f32' else '')
    require(type(value) is int,'noninteger constant')
    bits=64 if kind in ('i64','u64') else 32
    lo=0 if kind.startswith('u') else -(1<<(bits-1));hi=(1<<bits)-1 if kind.startswith('u') else (1<<(bits-1))-1
    require(lo<=value<=hi,'integer constant outside '+kind)
    suffix='ULL' if kind=='u64' else 'LL' if kind=='i64' else 'U' if kind=='u32' else ''
    return TYPES[kind]+'('+str(value)+suffix+')'

def expr(node,fields,args):
    require(isinstance(node,dict),'expression must be typed object')
    kind=node.get('kind',node.get('op'));typ=node.get('type');typ='i32' if typ=='int' else typ
    require(typ in TYPES and typ!='void','unsupported expression type '+str(typ))
    if kind=='const':return literal(node.get('value'),typ)
    if kind in ('field','stat'):
        name=node.get('name');require(name in fields,'unbound named state field '+str(name))
        require(fields[name]['type']==typ,'field type differs: '+name)
        return 'state.'+ident(name)
    if kind=='arg':
        name=node.get('name');require(args.get(name)==typ,'unbound/mistyped argument '+str(name));return ident(name)
    if kind=='native':
        require(node.get('binding') in ('CapturedDamage','CapturedReportType','SourceMovingWay','Source41Origin','LiveFullUid','ClosedGarlic177Impact'),
                'unapproved native value binding')
        return 'native.'+node['binding']+'()'
    if kind=='select':
        require(node['condition'].get('type')=='bool' and node['yes'].get('type')==typ and node['no'].get('type')==typ,
                'conditional expression type differs')
        return '('+expr(node['condition'],fields,args)+' ? '+expr(node['yes'],fields,args)+' : '+expr(node['no'],fields,args)+')'
    if kind=='binary':
        operator=node.get('operator');require(operator in ('==','!=','<','<=','>','>=','&&','||','+','-','*','/'),'unsupported binary operator')
        left,right=node['left'],node['right'];lt=left.get('type');rt=right.get('type')
        require(lt==rt,'mixed binary types require explicit source conversion')
        require(operator not in ('&&','||') or lt=='bool','logical operand must be bool')
        require(typ=='bool' if operator in ('==','!=','<','<=','>','>=','&&','||') else typ==lt,'binary result type differs')
        if operator in ('+','-','*','/') and typ not in ('f32','f64'):
            raise ValueError('integer arithmetic requires explicit overflow/division adapter')
        return '('+expr(left,fields,args)+' '+operator+' '+expr(right,fields,args)+')'
    raise ValueError('unsupported expression '+str(kind))

def compile_ir(callback):
    require(callback.get('sourceVA') and callback.get('sourceHash'),'callback has no source pin')
    name=ident(callback.get('name') or 'Callback_'+str(callback.get('kind','shared'))+'_'+callback['sourceVA'])
    fields={};args={a['name']:a['type'] for a in callback.get('args',[])}
    for field in callback.get('typedState',[]):
        require(field['name'] not in fields,'duplicate state field')
        require(field['type'] in TYPES and field['type']!='void','unsupported state type')
        require(field.get('binding') and field['binding'].get('declaringType') and
                type(field['binding'].get('offset')) is int and field['binding'].get('width') in (1,2,4,8),
                'state field lacks typed source binding')
        fields[field['name']]=field
    ret=callback.get('returnType','void');require(ret in TYPES,'unsupported return type')
    signature=', '.join([TYPES[t]+' '+ident(n) for n,t in args.items()])
    if signature:signature=', '+signature
    prefix='template<class NativeOps> inline '+TYPES[ret]+' '+name+'(NativeOps& native' if callback.get('nativeFacadeOnly') else 'template<class State,class NativeOps> inline '+TYPES[ret]+' '+name+'(State& state,NativeOps& native'
    lines=[prefix+signature+') {']
    if callback.get('nativeFacadeOnly'):
        require(ret=='bool','native dispatch callback must return handled bool')
        lines+=['    if (!native.Source41Origin()) return false;',
                '    if (!native.LiveFullUid()) return true;',
                '    if (!native.BindingsReady()) return false;']
    dependencies=set(callback.get('deps',[]));has_return=False
    for guard in callback.get('guards',[]):
        require(guard.get('type')=='bool' and ret=='void','entry guards currently require void callback')
        lines.append('    if (!'+expr(guard,fields,args)+') return;')
    for op in callback.get('orderedOps',[]):
        require(not has_return,'operation after unconditional Return')
        code=[];kind=OPS.get(op.get('op'));require(kind is not None,'unsupported operation '+str(op.get('op')))
        if kind=='SetField':
            name_field=op.get('field');require(name_field in fields,'unbound write '+str(name_field))
            require(op['value']['type']==fields[name_field]['type'],'write type differs')
            code=[f'state.{ident(name_field)} = '+expr(op['value'],fields,args)+';']
        elif kind=='Return':
            if ret=='void':require('value' not in op,'void Return value');code=['return;']
            else:require(op['value']['type']==ret,'return type differs');code=['return '+expr(op['value'],fields,args)+';']
            has_return=not op.get('guard')
        else:
            binding=op.get('binding');require(isinstance(binding,str) and re.fullmatch(r'[A-Za-z_]\w*',binding),'native operation requires approved named binding')
            dependencies.add(kind+':'+binding)
            values=op.get('args',[]);require(isinstance(values,list),'ordered native args must be list')
            code=['native.'+binding+'('+', '.join(expr(a,fields,args) for a in values)+');']
        if op.get('guard'):
            require(op['guard'].get('type')=='bool','operation guard not bool')
            lines.append('    if ('+expr(op['guard'],fields,args)+') { '+' '.join(code)+' }')
        else:lines.extend('    '+line for line in code)
    require(ret=='void' or has_return,'value callback lacks unconditional Return')
    lines.append('}')
    return name,'\n'.join(lines)+'\n',sorted(dependencies)

def lower_projectile(callback):
    """Finite semantic bindings for E2's source-pinned projectile IR.

    This maps semantic bundles, not printed ISIL operands or arbitrary offsets.
    The native facade re-resolves actor/target full generations per operation.
    """
    c=json.loads(json.dumps(callback));c['nativeFacadeOnly']=True;c['returnType']='bool'
    label=c.get('callback','')
    c['name']='Projectile'+str(c['kind'])+('Land' if 'Land' in label else 'Hit')
    field_map={('Bullet','_damage',228,4):'CapturedDamage',
               ('Bullet','fromType',160,4):'CapturedReportType',
               ('Bullet','_moveWay',200,4):'SourceMovingWay'}
    def value(node):
        require(isinstance(node,dict),'untyped projectile expression')
        if node.get('kind')=='field':
            key=(node.get('declaringType'),node.get('name'),node.get('offset'),node.get('width'))
            require(key in field_map and node.get('type')=='i32','unmapped projectile source field '+str(key))
            return {'kind':'native','type':'i32','binding':field_map[key]}
        if node.get('kind')=='binary':
            return {'kind':'binary','type':node['type'],'operator':node.get('operator',node.get('op')),
                    'left':value(node['left']),'right':value(node['right'])}
        require(node.get('kind')=='const','unmapped projectile expression '+str(node.get('kind')))
        return node
    operations=[]
    for original in c['orderedOps']:
        require(original.get('sourceProof',{}).get('sourceVA')==c['sourceVA'] or original['op']=='Return','operation lacks exact source callback proof')
        op={'op':original['op']}
        if original['op']=='Damage':
            require(original.get('backend')=='Zombie::TakeDamage','damage backend differs')
            op.update(binding='Damage',args=[value(original['amount']),value(original['sourceDamageType']),value(original['reportType']),{'kind':'const','type':'bool','value':False}])
        elif original['op']=='Produce':
            require(original.get('produce')=='SourceEffect' and original.get('backend')=='SpawnNativeSourceEffect269','unclosed production operation')
            op.update(binding='SourceEffect',args=[value(original['kind'])])
        elif original['op']=='Status':
            if original.get('status')=='SourceSoundRange':
                require(original.get('backend')=='LawnNet::NetPlaySourceSound284','sound backend differs')
                require(not original.get('guard'),'guarded source sound range is not yet reviewed')
                expected={'minimum':('i32',98),'exclusiveMaximum':('i32',100),'volume':('f32',.5),'pitch':('f32',1.0)}
                for key,(typ,constant) in expected.items():
                    node=original.get(key,{})
                    require(node.get('kind')=='const' and node.get('type')==typ and node.get('value')==constant,
                            'source sound range does not have the reviewed finite tuple')
                operations.append({'op':'Status','binding':'SourceSoundRange','args':[value(original['minimum']),value(original['exclusiveMaximum'])]})
                continue
            bindings={'Jalaed':('ApplyNativeAction266Jalaed','Jalaed'),
                      'ImpactSound':('Projectile::PlayImpactSound','SourceImpactSound'),
                      'RetireProjectile':('Projectile::Die','RetireFullUid'),
                      'ClosedGarlic177Impact':('ApplyNativeGarlic177Impact','ClosedGarlic177Impact')}
            require(original.get('status') in bindings,'unclosed projectile status')
            api,binding=bindings[original['status']];require(original.get('backend')==api,'status backend differs')
            op.update(binding=binding,args=[])
        elif original['op']=='Return':op['value']=value(original['value'])
        else:raise ValueError('unmapped projectile operation '+str(original['op']))
        if original.get('guard'):op['guard']=value(original['guard'])
        operations.append(op)
    if c['kind']==175 and 'Land' not in label:
        damages=[(i,o) for i,o in enumerate(operations) if o['op']=='Damage']
        require(len(damages)==2,'Jala175 does not have the exact two damage branches')
        (first,a),(second,b)=damages
        require(second==first+1 and a['guard']['operator']=='==' and b['guard']['operator']=='!=' and
                a['guard']['left']==b['guard']['left'] and a['guard']['right']==b['guard']['right'] and
                a['args'][0]==b['args'][0] and a['args'][2:]==b['args'][2:],
                'Jala175 damage branches are not exact complements')
        a['args'][1]={'kind':'select','type':'i32','condition':a.pop('guard'),'yes':a['args'][1],'no':b['args'][1]}
        del operations[second] # Capture the branch before Damage; never re-read after a callback.
    if c['kind']==177:
        require(len(operations)==2 and operations[0].get('binding')=='ClosedGarlic177Impact' and operations[1]['op']=='Return',
                'Garlic177 bundle is not the exact whole callback')
        # Native handled=false means unsupported metadata BEFORE side effects.
        # Preserve the canonical bundle's fallthrough result, rather than an
        # artificial source-void-to-native-true conversion.
        operations=[{'op':'Return','value':{'kind':'native','type':'bool','binding':'ClosedGarlic177Impact'}}]
    c['orderedOps']=operations;return c

def classify_atomic(function,declaration,classes,enums=None):
    enums=enums or {}
    op=declaration.get('classification',{});ret=declaration.get('returnType')
    if not op.get('locallyAtomic'):raise ValueError('not a proven atomic declaration')
    kind=MANAGED.get(ret,MANAGED.get(enums.get(ret)))
    if kind is None:
        if ret in classes or ret in ('object','string','GameObject','Zombie','Bullet','Plant'):kind='ref'
        elif op.get('kind')=='constantReturn':kind='i32' # Source enum width is proven by the typed primary classifier.
    require(kind in TYPES,'unmapped managed return type '+str(ret))
    category=op['kind'];fields=[];operations=[];arguments=[]
    if category=='emptyReturn':require(kind=='void','nonvoid RET without value');operations=[{'op':'Return'}]
    elif category in ('constantReturn','constantFloatReturn'):
        value=op.get('typedValues',{}).get(ret,op.get('value'))
        if value is None and kind not in ('ref','void'):
            value=op.get('valueBits')
        require(kind!='void','untyped void constant alias')
        operations=[{'op':'Return','value':{'kind':'const','type':kind,'value':value}}]
    elif category in ('instanceFieldRead','instanceConstantStore','instanceArgumentStore'):
        field=op.get('field');require(field is not None,'unbound source offset')
        typ=MANAGED.get(field['type'],MANAGED.get(enums.get(field['type'])));require(typ is not None and typ!='void','unmapped field type')
        name=field_name(field);fields=[{'name':name,'type':typ,'binding':field}]
        if category=='instanceFieldRead':
            require(kind==typ or ret==field['type'],'field/return type mismatch')
            kind=typ;operations=[{'op':'Return','value':{'kind':'field','type':typ,'name':name}}]
        elif category=='instanceConstantStore':
            require(kind=='void','field store returns nonvoid')
            value=op['valueBits'];bits=field['width']*8
            if typ.startswith('i') and value&(1<<(bits-1)):value-=1<<bits
            operations=[{'op':'SetField','field':name,'value':{'kind':'const','type':typ,'value':value}},{'op':'Return'}]
        else:
            require(kind=='void','argument store returns nonvoid')
            arg=op.get('argument');require(arg and arg['index']==0 and arg['type']==field['type'],'argument/field source type differs')
            arguments=[{'name':ident(arg['name']),'type':typ}]
            operations=[{'op':'SetField','field':name,'value':{'kind':'arg','type':typ,'name':arguments[0]['name']}},{'op':'Return'}]
    else:raise ValueError('unsupported atomic classification '+category)
    name='Atomic_'+function['va'].replace('0x','')+'_'+ident(ret)
    if fields:name+='_'+hashlib.sha256(json.dumps(fields,sort_keys=True).encode()).hexdigest()[:8]
    return {'name':name,'kind':None,'managedSignature':declaration['signature'],'sourceVA':function['va'],
            'sourceHash':op['bytesSha256'],'returnType':kind,'typedState':fields,'orderedOps':operations,
            'args':arguments,'deps':[],'proof':{'kind':'ExactTypedPE','classification':category,'bytes':op.get('bytesHex')}}

def enum_types(text):
    result={}
    for block in re.finditer(r'^// Namespace: ([^\n]*)\n(.*?)(?=^// Namespace: |\Z)',text,re.M|re.S):
        declaration=re.search(r'^public enum ([\w.]+)(?: : \w+)? // TypeDefIndex:',block[2],re.M)
        value=re.search(r'^\s*public (\w+) value__; // 0x0',block[2],re.M)
        if declaration and value:
            key=(block[1].strip()+'.' if block[1].strip() else '')+declaration[1]
            # Duplicate nested UI type names do not merge enum values here;
            # only an identical primitive storage type may be reused.
            if key in result and result[key]!=value[1]:result[key]=None
            elif key not in result:result[key]=value[1]
    return result

def constructor(function,declaration,classes):
    """Compile a complete simple constructor body with an explicit base binding.

    The base is a compile-time injected function, never a guessed native call.
    Calling order and named primitive field stores are preserved. Base closure
    remains a reported dependency until the native initializer is bound.
    """
    require(re.search(r'\bvoid \.ctor\(\)',declaration['signature']),'not parameterless constructor')
    owner=declaration['declaringType'];chain=[];current=owner
    while current in classes and current not in chain:
        chain.append(current);current=classes[current]['base']
    ancestors={m['va'] for cls in chain[1:] for m in classes[cls]['methods'] if m['method']=='.ctor'}
    machine=function.get('classification',{});body=function.get('body',{})
    fields=[];stores=[];target=None
    if machine.get('kind')=='tailCallWithConstantArgument' and machine.get('arguments')=={'rdx':0}:
        target=machine.get('target')
    else:
        text=body.get('decompiled_code','').replace('\r','');begin,end=text.find('{'),text.rfind('}')
        require(begin>=0 and end>begin,'constructor has no primary body')
        inner=re.sub(r'/\*.*?\*/|//[^\n]*','',text[begin+1:end],flags=re.S)
        statements=[s.strip() for s in inner.split(';') if s.strip()]
        require(len(statements)>=2 and statements[-1]=='return','constructor not straight-line return')
        call=re.fullmatch(r'FUN_([0-9a-f]+)\(param_1,0\)',statements[-2]);require(call is not None,'constructor base call not exact tail')
        target=hex(int(call[1],16))
        for statement in statements[:-2]:
            store=re.fullmatch(r'\*\(undefined([1248]) \*\)\(param_1 \+ (0x[0-9a-f]+)\) = (0x[0-9a-f]+|\d+)',statement)
            require(store is not None,'unrecognized constructor operation: '+statement[:100])
            width,offset,bits=int(store[1]),int(store[2],0),int(store[3],0)
            candidates=[f for cls in chain for f in classes[cls]['fields'] if not f['static'] and f['offset']==offset]
            require(len(candidates)==1,'constructor field offset is ambiguous')
            f=candidates[0];typ=MANAGED.get(f['type']);require(typ in TYPES and typ not in ('void','ref'),'constructor field type unsupported')
            actual_width={'bool':1,'u32':4,'i32':4,'u64':8,'i64':8,'f32':4,'f64':8}[typ]
            require(width==actual_width,'constructor field width differs')
            if typ in ('f32','f64'):value=struct.unpack('<f' if typ=='f32' else '<d',bits.to_bytes(width,'little'))[0]
            elif typ.startswith('i'):value=bits-(1<<(width*8)) if bits&(1<<(width*8-1)) else bits
            else:value=bits
            name=field_name(f);fields.append({'name':name,'type':typ,'binding':{**f,'width':width}})
            stores.append('    state.'+name+' = '+literal(value,typ)+';')
    require(target in ancestors,'constructor does not delegate to an actual ancestor constructor')
    name='Ctor_'+function['va'].replace('0x','')
    code='template<class State,class BaseConstructor> inline void '+name+'(State& state,BaseConstructor&& base) {\n'
    code+='\n'.join(stores)+'\n    base(state);\n}\n'
    return name,code,fields,{'targetVA':target,'hiddenMethodInfo':0,'nativeBinding':'Required','order':'own primitive stores before ancestor constructor'}

def actor_closure(inventory,report,boundaries):
    """Build actor admission candidates from complete scoped native bindings.

    A per-actor path certificate can close a specific sourcekind/mode path;
    unrelated branches of a global dispatcher need not block that actor.
    Atomic C++ exists separately from approved live field/native mappings.
    """
    methods=boundaries.get('methods',{});paths=boundaries.get('actorPaths',{})
    emitted={row['name']:row for row in report['emittedCallbacks']}
    generated=collections.defaultdict(list)
    for declaration in report['declarationCoverage']:
        if declaration['callback'] in emitted:generated[declaration['identity']].append(declaration)
    rows=[];missing=collections.defaultdict(set)
    for actor in inventory['actors']:
        if actor['group']!='plants':continue
        scoped=paths.get(str(actor['id']),{})
        # External lifecycle/input/damage/physics hooks are roots. Non-core
        # overrides remain roots even if they look like helpers: an unknown
        # derived virtual must not disappear behind a generic base adapter.
        # Core helpers are dependencies of the bound whole source method,
        # rather than artificially independent engine entrypoints.
        requirements={m['identity']:m for m in actor['effectiveVirtualMethods']
                      if m['method'] in ENTRY_HOOKS or m['declaringType'] not in CORE_TYPES}
        # Constructors and nonvirtual Animator callbacks cannot be hidden by a
        # matching vtable. Exact clip-event roots are supplied by asset proofs.
        for m in actor['methods']:
            if re.search(r'\bvoid \.ctor\(\)',m['signature']) or (m.get('slot') is None and m.get('method') in ENTRY_HOOKS):
                requirements.setdefault(m['identity'],m)
        for dependency in scoped.get('requiredMethods',[]):
            matches=[m for m in actor['methods'] if m['identity']==dependency]
            require(len(matches)==1,'required actor dependency is absent '+dependency)
            requirements.setdefault(dependency,matches[0])
        events=scoped.get('animationEvents')
        if isinstance(events,list):
            for name in events:
                matches=[m for m in actor['methods'] if any(d['method']==name and d['declaringType'] in actor['lineage']
                          for d in inventory.get('methodDeclarations',{}).get(m['identity'],[m]))]
                if len(matches)==1:requirements.setdefault(matches[0]['identity'],matches[0])
                else:missing['UnresolvedAnimatorCallback:'+name].add(actor['id'])
        open_roots=[];closed=[]
        for identity,method in requirements.items():
            binding=methods.get(identity)
            pure_matches=[d for d in generated.get(identity,[]) if d.get('pureNoState') and
                          d['declaringType']==method.get('declaringType') and d['signature']==method.get('signature')]
            per_actor=scoped.get('methods',{}).get(identity)
            if per_actor:
                require(per_actor.get('scope')=='perActorPath' and per_actor.get('sourceKind')==actor['id'] and
                        per_actor.get('mode')=='NativeFusionAdventure' and per_actor.get('sourceHash') and
                        per_actor.get('argumentProof') and per_actor.get('nativeBinding'),
                        'incomplete per-actor path certificate '+actor['key'])
                binding=per_actor
            if binding:
                require(binding.get('sourceHash') and binding.get('argumentProof') and binding.get('nativeBinding'),
                        'native terminal lacks semantic argument proof '+identity)
                require(binding.get('scope') in ('wholeMethod','perActorPath'),'unsupported boundary scope')
                closed.append({'identity':identity,'nativeBinding':binding['nativeBinding'],'scope':binding['scope']})
            elif pure_matches:
                pure=pure_matches[0]
                closed.append({'identity':identity,'nativeBinding':'Source41Generated::'+pure['callback'],
                               'scope':'compiledPureNoState','sourceHash':pure['sourceHash']})
            else:
                reason='GeneratedCppNeedsNativeBinding' if identity in generated else 'NoCompleteCppOrNativeBoundary'
                open_roots.append({'identity':identity,'method':method.get('method'),'reason':reason})
                missing[identity].add(actor['id'])
        gates={name:bool(isinstance(scoped.get(name),dict) and scoped[name].get('proofHash') and
                         scoped[name].get('scope')=='NativeFusionAdventure')
               for name in ('globalIdAndTags','stateAndFNS','resources','acquisition')}
        if not isinstance(events,list):gates['animationEventRoots']=False
        else:gates['animationEventRoots']=all('UnresolvedAnimatorCallback:'+name not in missing or actor['id'] not in missing['UnresolvedAnimatorCallback:'+name] for name in events)
        ready=bool(actor['classMappingComplete'] and not open_roots and all(gates.values()))
        rows.append({'id':actor['id'],'sourceClass':actor['sourceClass'],'nativeCandidate':ready,
                     'closedRoots':closed,'unclosedRoots':open_roots,'gates':gates,'activation':False})
    return {'schema':1,'sourceBinarySha256':inventory['sourceBinarySha256'],'actors':rows,
            'nativeCandidates':[r['id'] for r in rows if r['nativeCandidate']],
            'rootPolicy':{'externalHooks':sorted(ENTRY_HOOKS),'derivedOverrides':'all non-core virtual overrides',
                          'nativeTerminalRequirement':'Complete source callback semantics including reachable helpers/virtual dependencies; no ABI/name-only binding'},
            'sharedMissingBoundaries':sorted([{'identityOrReason':key,'actorCount':len(ids),'actorIds':sorted(ids)} for key,ids in missing.items()],key=lambda r:(-r['actorCount'],r['identityOrReason']))}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--inventory',type=Path,required=True);parser.add_argument('--types',type=Path,required=True)
    parser.add_argument('--evidence',type=Path,required=True);parser.add_argument('--callbacks',type=Path)
    parser.add_argument('--timing-manifest',type=Path);parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--native-boundaries',type=Path)
    parser.add_argument('--family-profiles',type=Path)
    parser.add_argument('--dump',type=Path)
    args=parser.parse_args();inv=read(args.inventory);types=read(args.types);evidence=read(args.evidence)
    require(inv['sourceBinarySha256']==evidence['sourceBinarySha256']==types['sourceBinarySha256'],'source identities differ')
    enums={}
    if args.dump:
        require(digest(args.dump)==inv['dumpSha256'],'typed enum dump identity differs')
        enums=enum_types(args.dump.read_text(encoding='utf-8-sig'))
    callbacks=[];rejected=[];seen=set();declaration_coverage=[]
    for identity,function in sorted(evidence['functions'].items()):
        for declaration in function.get('declarationClassifications',[]):
            try:
                callback=classify_atomic(function,declaration,types['classes'],enums)
                declaration_coverage.append({'identity':identity,'declaringType':declaration['declaringType'],'signature':declaration['signature'],
                                             'callback':callback['name'],'pureNoState':not callback['typedState'],
                                             'sourceHash':callback['sourceHash']})
                key=(callback['name'],json.dumps(callback['orderedOps'],sort_keys=True))
                if key not in seen:callbacks.append(callback);seen.add(key)
            except (ValueError,KeyError) as error:
                rejected.append({'identity':identity,'declaringType':declaration.get('declaringType'),'signature':declaration.get('signature'),'reason':str(error)})
    if args.callbacks:
        extra=read(args.callbacks);require(extra.get('sourceBinarySha256')==inv['sourceBinarySha256'],'callback binary identity differs')
        for callback in extra.get('callbacks',[]):
            try:callbacks.append(lower_projectile(callback) if callback.get('template') else callback)
            except (ValueError,KeyError) as error:rejected.append({'sourceVA':callback.get('sourceVA'),'reason':'native lowering: '+str(error)})
    args.output.mkdir(parents=True,exist_ok=True)
    header=['// Generated finite callbacks. No activation; source/native bindings require integration.\n#pragma once\n#include <cstdint>\nnamespace LawnFusion { namespace Source41Generated {\n']
    emitted=[];state_fields={};ctor_rows=[];ctor_names=set()
    for callback in callbacks:
        try:
            name,code,deps=compile_ir(callback)
            require(name not in {r['name'] for r in emitted},'duplicate generated callback name '+name)
            header.append(code)
            for f in callback.get('typedState',[]):
                require(f['name'] not in state_fields or state_fields[f['name']]==f,'conflicting typed state binding')
                state_fields[f['name']]=f
            emitted.append({'name':name,'sourceVA':callback['sourceVA'],'sourceHash':callback['sourceHash'],'kind':callback.get('kind'),
                            'deps':deps,'scope':'CompiledCallbackNeedsNativeBinding','nativeReady':False})
        except (ValueError,KeyError) as error:
            rejected.append({'sourceVA':callback.get('sourceVA'),'name':callback.get('name'),'reason':str(error)})
    ctor_header=['// Complete simple source constructor bodies; base initializer binding remains mandatory.\n#pragma once\nnamespace LawnFusion { namespace Source41Generated {\n']
    for identity,function in sorted(evidence['functions'].items()):
        for declaration in function.get('declarationClassifications',[]):
            if not re.search(r'\bvoid \.ctor\(\)',declaration.get('signature','')):continue
            try:
                name,code,fields,dependency=constructor(function,declaration,types['classes'])
                if name not in ctor_names:ctor_header.append(code);ctor_names.add(name)
                for f in fields:
                    require(f['name'] not in state_fields or state_fields[f['name']]==f,'conflicting constructor field')
                    state_fields[f['name']]=f
                ctor_rows.append({'name':name,'sourceVA':function['va'],'declaringType':declaration['declaringType'],
                                  'proof':function.get('primaryPE'),'dependency':dependency,'nativeReady':False})
            except (ValueError,KeyError) as error:
                rejected.append({'identity':identity,'declaringType':declaration.get('declaringType'),'reason':'constructor: '+str(error)})
    ctor_header.append('}}\n');(args.output/'Source41Constructors.h').write_text(''.join(ctor_header),encoding='utf-8')
    header.append('}}\n');(args.output/'Source41Callbacks.h').write_text(''.join(header),encoding='utf-8')
    state=['// Test/accessor contract only; not a second actor world.\n#pragma once\n#include <cstdint>\nstruct Source41StateFixture {\n']
    state+=['    '+TYPES[f['type']]+' '+ident(name)+'{};\n' for name,f in sorted(state_fields.items())]
    state.append('};\n');(args.output/'Source41StateFixture.h').write_text(''.join(state),encoding='utf-8')
    if args.timing_manifest:
        timing=read(args.timing_manifest);require(timing['sourceBinarySha256']==inv['sourceBinarySha256'],'timing binary differs')
        text=['// Existing FusionShooterTimingProfile; no new runtime types or activation.\n']
        rows=timing['profiles']
        for i,r in enumerate(rows):text.append('constexpr double generatedEvents'+str(i)+'[]={'+','.join(repr(x)for x in r['eventClipSeconds'])+'};\n')
        text.append('constexpr FusionShooterTimingProfile source41GeneratedProfiles[]={\n')
        for i,r in enumerate(rows):
            text.append('    {'+','.join([str(r['kind']),repr(r['attackIntervalSeconds'])+'f','generatedEvents'+str(i),repr(r['stateSpeed']),repr(r['clipDurationSeconds']),'true' if r['speedParameterActive'] else 'false',str(r['projectileKind']),json.dumps(r['visualState']),json.dumps(r['muzzleNodePath']),repr(r['muzzleOffsetX'])+'f'])+'},\n')
        text.append('};\n');(args.output/'Source41FamilyProfiles.inc').write_text(''.join(text),encoding='utf-8')
    if args.family_profiles:
        family=read(args.family_profiles);require(family['sourceBinarySha256']==inv['sourceBinarySha256'],'family profile binary differs')
        text=['// Existing FusionLobberProfile regression rows; catalog still owns activation.\nconstexpr FusionLobberProfile source41GeneratedLobbers[]={\n']
        seen_profiles=set()
        for row in family['lobbers']:
            require(row.get('sourceHash') and row['nativeType'] in ('PROJECTILE_KERNEL','PROJECTILE_BUTTER','PROJECTILE_CABBAGE','PROJECTILE_MELON','PROJECTILE_WINTERMELON'),
                    'family profile lacks reviewed native carrier proof')
            key=(row['kind'],bool(row['alternate']));require(key not in seen_profiles,'duplicate family profile');seen_profiles.add(key)
            require(type(row['damage']) is int and 0<=row['damage']<=2147483647,'invalid profile damage')
            text.append('    {'+','.join([str(row['kind']),str(row['projectileKind']),row['nativeType'],str(row['damage']),'0','0','true' if row['alternate'] else 'false'])+'},\n')
        text.append('};\n');(args.output/'Source41LobberProfiles.inc').write_text(''.join(text),encoding='utf-8')
    write(args.output/'callbacks.json',{'schema':1,'sourceBinarySha256':inv['sourceBinarySha256'],'callbacks':callbacks,'activation':False})
    report={'schema':1,'sourceBinarySha256':inv['sourceBinarySha256'],
          'inputs':{name:{'file':p.name,'sha256':digest(p)} for name,p in [('inventory',args.inventory),('types',args.types),('evidence',args.evidence)]},
          'emittedCallbacks':emitted,'declarationCoverage':declaration_coverage,'unsupported':rejected,
          'constructors':ctor_rows,
          'typedFields':list(state_fields.values()),'counts':{'generatedCppCallbacks':len(emitted),'typedStateFields':len(state_fields),
          'generatedConstructorBodies':len(ctor_names),'constructorDeclarationsCovered':len(ctor_rows),
          'declarationsCovered':len(declaration_coverage),'unsupportedDeclarations':len(rejected)},'actorsActivated':0,'nativeRuntime':'Not executed'}
    write(args.output/'compile-report.json',report)
    boundaries=read(args.native_boundaries) if args.native_boundaries else {}
    if boundaries:require(boundaries['sourceBinarySha256']==inv['sourceBinarySha256'],'native boundary binary differs')
    write(args.output/'actor-closure.json',actor_closure(inv,report,boundaries))
    print(json.dumps({'callbacks':len(emitted),'constructors':len(ctor_names),'fields':len(state_fields),'unsupported':len(rejected)}))

if __name__=='__main__':main()
