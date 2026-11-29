import copy,importlib.util,json
from pathlib import Path
import unittest
W=Path(__file__).resolve().parent
s=importlib.util.spec_from_file_location('compiler',W/'compile_behavior41.py')
c=importlib.util.module_from_spec(s);s.loader.exec_module(c)

def callback():return {'name':'Test','sourceVA':'0x180000010','sourceHash':'a'*64,'returnType':'void','typedState':[],'orderedOps':[{'op':'Return'}]}

class CompilerTests(unittest.TestCase):
    def test_unknown_operation_is_rejected(self):
        cb=callback();cb['orderedOps']=[{'op':'GuessedUnityAI'}]
        with self.assertRaisesRegex(ValueError,'unsupported operation'):c.compile_ir(cb)

    def test_missing_source_pin_is_rejected(self):
        cb=callback();del cb['sourceHash']
        with self.assertRaisesRegex(ValueError,'source pin'):c.compile_ir(cb)

    def test_unbound_field_cannot_compile(self):
        with self.assertRaisesRegex(ValueError,'unbound named state'):c.expr({'kind':'field','type':'f32','name':'HP'}, {}, {})

    def test_field_requires_type_and_actual_offset(self):
        cb=callback();cb['typedState']=[{'name':'HP','type':'f32','binding':{}}]
        with self.assertRaisesRegex(ValueError,'typed source binding'):c.compile_ir(cb)

    def test_integer_overflow_not_silently_cpp_undefined_behavior(self):
        n={'kind':'binary','type':'i32','operator':'+','left':{'kind':'const','type':'i32','value':1},'right':{'kind':'const','type':'i32','value':2}}
        with self.assertRaisesRegex(ValueError,'overflow'):c.expr(n,{}, {})

    def test_no_fallthrough_after_return(self):
        cb=callback();cb['orderedOps']+=[{'op':'Status','binding':'Foo','args':[]}]
        with self.assertRaisesRegex(ValueError,'after unconditional Return'):c.compile_ir(cb)

    def test_noncanonical_bool_rejected(self):
        with self.assertRaisesRegex(ValueError,'bool'):c.literal(3,'bool')

    def test_unknown_projectile_field_is_not_aliased(self):
        source=next(x for x in json.loads((W/'reference/behavior41-test-callbacks.json').read_text(encoding='utf-8'))['callbacks'] if x['kind']==175 and x['callback']=='HitZombie')
        source=copy.deepcopy(source);source['orderedOps'][1]['amount']['offset']=229
        with self.assertRaisesRegex(ValueError,'unmapped projectile source field'):c.lower_projectile(source)

    def test_actual175_complementary_branches_emit_one_damage(self):
        source=next(x for x in json.loads((W/'reference/behavior41-test-callbacks.json').read_text(encoding='utf-8'))['callbacks'] if x['kind']==175 and x['callback']=='HitZombie')
        normalized=c.lower_projectile(source);name,code,deps=c.compile_ir(normalized)
        self.assertEqual(code.count('native.Damage('),1)
        self.assertIn(' ? ',code)
        self.assertLess(code.index('native.Jalaed('),code.index('native.Damage('))

    def test_per_actor_path_does_not_claim_entire_global_dispatch(self):
        method={'identity':'sha:0x1','method':'GetPlantTag','declaringType':'Leaf','signature':'public virtual bool GetPlantTag() { }'}
        actors=[{'id':i,'group':'plants','key':'plants:'+str(i),'sourceClass':'Leaf','classMappingComplete':True,'effectiveVirtualMethods':[method],'methods':[],'lineage':['Leaf']} for i in (1,2)]
        inv={'sourceBinarySha256':'sha','actors':actors}
        gate={n:{'proofHash':'p','scope':'NativeFusionAdventure'}for n in ('globalIdAndTags','stateAndFNS','resources','acquisition')}
        boundary={'actorPaths':{'1':{**gate,'animationEvents':[],'methods':{'sha:0x1':{'scope':'perActorPath','sourceKind':1,'mode':'NativeFusionAdventure','sourceHash':'h','argumentProof':'p','nativeBinding':'ActualTagPath'}}}}}
        result=c.actor_closure(inv,{'emittedCallbacks':[],'declarationCoverage':[]},boundary)
        self.assertEqual(result['nativeCandidates'],[1])
        self.assertTrue(result['actors'][1]['unclosedRoots'])

    def test_wrong_kind_path_certificate_rejected(self):
        actor={'id':2,'group':'plants','key':'plants:2','sourceClass':'Leaf','classMappingComplete':True,'effectiveVirtualMethods':[{'identity':'sha:0x1','method':'OnEat','declaringType':'Leaf'}],'methods':[],'lineage':['Leaf']}
        boundary={'actorPaths':{'2':{'methods':{'sha:0x1':{'scope':'perActorPath','sourceKind':1,'mode':'NativeFusionAdventure','sourceHash':'h','argumentProof':'p','nativeBinding':'Foo'}}}}}
        with self.assertRaisesRegex(ValueError,'per-actor path'):c.actor_closure({'sourceBinarySha256':'sha','actors':[actor]},{'emittedCallbacks':[],'declarationCoverage':[]},boundary)

    def test_typed_argument_setter_emits_actual_write(self):
        declaration={'declaringType':'Plant','signature':'public void UpdateMagnetCount(int count) { }','returnType':'void',
                     'classification':{'kind':'instanceArgumentStore','locallyAtomic':True,'bytesSha256':'p',
                       'field':{'name':'magnetCount','type':'int','offset':276,'width':4,'declaringType':'Plant'},
                       'argument':{'name':'count','type':'int','index':0,'abiLocation':'rdx'}}}
        callback=c.classify_atomic({'va':'0x1804d4a90'},declaration,{})
        name,code,deps=c.compile_ir(callback)
        self.assertIn('std::int32_t count',code)
        self.assertIn('state.Plant__magnetCount__276 = count;',code)

    def test_enum_setter_needs_exact_underlying_type(self):
        declaration={'declaringType':'Entity','signature':'public void set_Team(Team value) { }','returnType':'void',
                     'classification':{'kind':'instanceArgumentStore','locallyAtomic':True,'bytesSha256':'p',
                       'field':{'name':'Team','type':'Team','offset':32,'width':4,'declaringType':'Entity'},
                       'argument':{'name':'value','type':'Team','index':0,'abiLocation':'rdx'}}}
        with self.assertRaisesRegex(ValueError,'unmapped field type'):c.classify_atomic({'va':'0x18045cd00'},declaration,{})
        callback=c.classify_atomic({'va':'0x18045cd00'},declaration,{}, {'Team':'int'})
        self.assertEqual(callback['typedState'][0]['type'],'i32')

    def test_bindings_ready_is_before_first_side_effect(self):
        source=next(x for x in json.loads((W/'reference/behavior41-test-callbacks.json').read_text(encoding='utf-8'))['callbacks'] if x['kind']==175 and x['callback']=='HitZombie')
        name,code,deps=c.compile_ir(c.lower_projectile(source))
        self.assertLess(code.index('native.LiveFullUid'),code.index('native.BindingsReady'))
        self.assertLess(code.index('native.BindingsReady'),code.index('native.Jalaed'))

    def test_kernel_sound_tuple_is_exact(self):
        source=next(x for x in json.loads((W/'reference/behavior41-test-callbacks.json').read_text(encoding='utf-8'))['callbacks'] if x['kind']==54 and x['callback']=='HitZombie')
        name,code,deps=c.compile_ir(c.lower_projectile(source))
        self.assertIn('native.SourceSoundRange(std::int32_t(98), std::int32_t(100));',code)
        self.assertLess(code.index('native.SourceSoundRange'),code.index('native.Damage'))
        for key in ('minimum','exclusiveMaximum','volume','pitch'):
            bad=copy.deepcopy(source);bad['orderedOps'][0][key]['value']=3
            with self.assertRaisesRegex(ValueError,'finite tuple'):c.lower_projectile(bad)

    def test_guarded_sound_fails_closed(self):
        source=next(x for x in json.loads((W/'reference/behavior41-test-callbacks.json').read_text(encoding='utf-8'))['callbacks'] if x['kind']==54 and x['callback']=='HitZombie')
        source=copy.deepcopy(source);source['orderedOps'][0]['guard']={'kind':'const','type':'bool','value':True}
        with self.assertRaisesRegex(ValueError,'guarded source sound'):c.lower_projectile(source)

if __name__=='__main__':unittest.main(verbosity=2)
