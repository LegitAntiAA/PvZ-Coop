import hashlib
import importlib.util
import json
import tempfile
from pathlib import Path
import unittest

TOOL=Path(__file__).resolve().with_name('export_source41.py')
spec=importlib.util.spec_from_file_location('source41',TOOL);e=importlib.util.module_from_spec(spec);spec.loader.exec_module(e)

class Source41Tests(unittest.TestCase):
    def test_dense_plant_cohort_rejects_duplicates_and_unknown_members(self):
        cases=(('FIRST_FAMILY_PLANTS',e.FIRST_FAMILY_PLANTS+(e.FIRST_FAMILY_PLANTS[0],),'Duplicate first-family plant'),
               ('FIRST_FAMILY_APPENDED_PLANTS',e.FIRST_FAMILY_APPENDED_PLANTS+(e.FIRST_FAMILY_APPENDED_PLANTS[0],),'Duplicate appended plant'),
               ('FIRST_FAMILY_APPENDED_PLANTS',e.FIRST_FAMILY_APPENDED_PLANTS+(60000,),'Appended plant lacks source lookup'))
        for field,value,reason in cases:
            with self.subTest(field=field,reason=reason):
                original=getattr(e,field)
                try:
                    setattr(e,field,value)
                    with self.assertRaisesRegex(ValueError,reason):e.first_family({})
                finally:setattr(e,field,original)

    def test_zombie_book_only_append_rejects_invalid_members(self):
        cases=(('FIRST_FAMILY_BOOK_ONLY_ZOMBIES',(41,41),'Duplicate book-only zombie'),
               ('FIRST_FAMILY_BOOK_ONLY_ZOMBIES',(65534,),'Book-only zombie lacks source lookup'),
               ('FIRST_FAMILY_BOOK_ONLY_ZOMBIES',(55,),'Book-only zombie duplicates native append'))
        for field,value,reason in cases:
            with self.subTest(field=field,value=value):
                before=getattr(e,field)
                try:
                    setattr(e,field,value)
                    with self.assertRaisesRegex(ValueError,reason):e.first_family({})
                finally:setattr(e,field,before)

    def test_native_cohort_requires_verified_complete_source_rows(self):
        row={'stats':{'hasStats':True,'values':dict(attackIntervalSeconds=1.5,
            productionIntervalSeconds=0.0,damage=20,maxHealth=300,rechargeSeconds=7.5,sunCost=100)},
            'almanac':{'name':'Plant','info':'Info','introduce':'Lore','cost':''},
            'sourceFieldsSha256':'a'*64,'assets':{'verified':True},'enumName':'Plant'}
        plants=[dict(row,id=k) for k in e.FIRST_FAMILY_PLANTS]
        bullets=[{'id':k,'name':'Bullet'+str(k)} for k in e.FIRST_FAMILY_BULLETS]
        zombies=[dict(row,id=k,stats={'hasStats':True,'values':dict(theAttackDamage=50,
            theMaxHealth=270,theFirstArmorMaxHealth=0,theSecondArmorMaxHealth=0)}) for k in e.FIRST_FAMILY_ZOMBIES]
        files={'plants.json':json.dumps(plants).encode(),'enums.json':json.dumps({'BulletType':bullets}).encode(),
               'zombies.json':json.dumps(zombies).encode()}
        native=e.first_family(files)['FusionSource41CohortData.inc']
        self.assertNotIn(b'{934,',native)
        self.assertNotIn(b'{1047,',native)
        self.assertIn(b'kFusionSource41FirstZombieStats',native)
        files['zombies.json']=json.dumps(zombies[1:]).encode()
        with self.assertRaisesRegex(ValueError,'Missing first-family zombie'):e.first_family(files)
        zombies[0]['stats']['hasStats']=False;files['zombies.json']=json.dumps(zombies).encode()
        with self.assertRaisesRegex(ValueError,'Incomplete first-family zombie'):e.first_family(files)
        zombies[0]['stats']['hasStats']=True;files['zombies.json']=json.dumps(zombies).encode()
        plants[0]['assets']=None
        files['plants.json']=json.dumps(plants).encode()
        with self.assertRaisesRegex(ValueError,'Incomplete first-family'):e.first_family(files)

    def test_native_cohort_does_not_fill_missing_projectiles(self):
        with self.assertRaisesRegex(ValueError,'Missing first-family plant'):
            e.first_family({'plants.json':b'[]','enums.json':b'{"BulletType": []}'})

    def test_namespace_ids_remain_separate(self):
        text='// Namespace: \npublic enum PlantType // TypeDefIndex: 1\n{\n public const PlantType Peashooter = 0;\n}\n// Namespace: NewTravel\npublic enum PlantType // TypeDefIndex: 2\n{\n public const PlantType Ulti_cherryGatling = 0;\n}\n'
        types=e.dump_types(text)
        self.assertEqual(types['PlantType']['values'],[{'name':'Peashooter','id':0}])
        self.assertEqual(types['NewTravel.PlantType']['values'],[{'name':'Ulti_cherryGatling','id':0}])

    def test_duplicate_primary_type_rejected(self):
        one='// Namespace: \npublic class Plant // TypeDefIndex: 1\n{\n}\n'
        with self.assertRaises(ValueError):e.dump_types(one+one)

    def test_duplicate_id_rejected(self):
        with self.assertRaises(ValueError):e.index([{'id':2},{'id':2}],'id','fixture')

    def test_paths_reject_escape_and_private_absolute(self):
        for path in ['../x','C:/x','/tmp/x','a/../b','a\\b','a//b']:
            with self.subTest(path=path),self.assertRaises(ValueError):e.relative_path(path)

    def test_nonfinite_numbers_rejected(self):
        for value in ['nan','inf','-inf']:
            with self.subTest(value=value),self.assertRaises(ValueError):e.number(value)

    def test_signed_cost_and_integer_precision(self):
        self.assertEqual(e.number('-125',True),-125)
        with self.assertRaises(ValueError):e.number('2.5',True)
        with self.assertRaises(ValueError):e.number('2147483648',True)
        with self.assertRaises(ValueError):e.number('1e100')

    def test_local_namespace_base_precedes_global(self):
        types={'Plant':{'namespace':'','bases':''},'Base':{'namespace':'','bases':'Plant'},
               'N.Base':{'namespace':'N','bases':''},'N.Leaf':{'namespace':'N','bases':'Base'}}
        self.assertFalse(e.derives(types,'N.Leaf','Plant'))

    def test_input_hash_tamper_detected(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);(root/'value.json').write_bytes(b'original');inputs=e.Inputs(root)
            expected=hashlib.sha256(b'original').hexdigest();inputs.proof('value.json',expected)
            (root/'value.json').write_bytes(b'changed')
            with self.assertRaises(ValueError):inputs.proof('value.json',expected)

    def test_unpinned_loadall_asset_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);(root/'Data').mkdir();(root/'Data/a.asset').write_text('pinned')
            e.validate_asset_set(e.Inputs(root),'Data',['Data/a.asset'])
            (root/'Data/b.asset').write_text('unreviewed')
            with self.assertRaises(ValueError):e.validate_asset_set(e.Inputs(root),'Data',['Data/a.asset'])

    def root_fixture(self,folder):
        root=Path(folder);guid='1'*32
        (root/'Plant.cs').write_text('public class Pea : Plant {}',encoding='utf-8')
        (root/'Plant.cs.meta').write_text('guid: '+guid+'\n',encoding='utf-8')
        prefab='--- !u!1 &10\nGameObject:\n  m_Component:\n  - component: {fileID: 30}\n--- !u!4 &20\nTransform:\n  m_GameObject: {fileID: 10}\n  m_Father: {fileID: 0}\n--- !u!114 &30\nMonoBehaviour:\n  m_GameObject: {fileID: 10}\n  m_Script: {fileID: 11500000, guid: '+guid+', type: 3}\n  thePlantType: 0\n'
        (root/'Pea.prefab').write_text(prefab,encoding='utf-8')
        scripts={guid:{'path':'Plant.cs','sha256':e.digest(root/'Plant.cs'),'metaPath':'Plant.cs.meta','metaSha256':e.digest(root/'Plant.cs.meta')}}
        types={'Plant':{'namespace':'','bases':''},'Pea':{'namespace':'','bases':'Plant'}}
        return root,scripts,types

    def test_exact_root_guid_join_preserves_serialized_default(self):
        with tempfile.TemporaryDirectory() as folder:
            root,scripts,types=self.root_fixture(folder)
            result=e.root_class(e.Inputs(root),'Pea.prefab',types,scripts,'Plant')
            self.assertEqual(result['className'],'Pea');self.assertEqual(result['serializedKind'],0)

    def test_foreign_gameobject_component_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            root,scripts,types=self.root_fixture(folder);p=root/'Pea.prefab'
            p.write_text(p.read_text().replace('MonoBehaviour:\n  m_GameObject: {fileID: 10}','MonoBehaviour:\n  m_GameObject: {fileID: 99}'))
            with self.assertRaises(ValueError):e.root_class(e.Inputs(root),'Pea.prefab',types,scripts,'Plant')

    def test_unknown_root_guid_not_guessed_by_name(self):
        with tempfile.TemporaryDirectory() as folder:
            root,scripts,types=self.root_fixture(folder)
            with self.assertRaises(ValueError):e.root_class(e.Inputs(root),'Pea.prefab',types,{},'Plant')

    def test_duplicate_prefab_fileid_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            root,scripts,types=self.root_fixture(folder);p=root/'Pea.prefab'
            with p.open('a') as f:f.write('--- !u!1 &10\nGameObject:\n')
            with self.assertRaises(ValueError):e.root_class(e.Inputs(root),'Pea.prefab',types,scripts,'Plant')

if __name__=='__main__':unittest.main(verbosity=2)
