"""Portable source-proof regressions using a small synthetic Unity fixture.

No installed game, AssetRipper dump, renderer, network or private paths needed.
Run with the tools/fusion directory on PYTHONPATH.
"""
from copy import deepcopy
import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest
import zlib

sys.dont_write_bytecode = True
import export_animation as animation
import source_animators as animators


class SourceAnimatorProofTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='source-animator-proof-')
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.prefab = self.root / 'actor.prefab'
        self.prefab.write_text('''--- !u!1 &1
GameObject:
  m_Component:
  - component: {fileID: 2}
  - component: {fileID: 3}
  m_Name: Actor
--- !u!4 &2
Transform:
  m_GameObject: {fileID: 1}
  m_Father: {fileID: 0}
  m_Children: []
--- !u!114 &3
MonoBehaviour:
  m_GameObject: {fileID: 1}
  m_Script: {fileID: 11500000, guid: 11111111111111111111111111111111, type: 3}
''', encoding='utf-8')
        self.write('Leaf.cs', 'public class Leaf : Base {}')
        self.write('Base.cs', 'public class Base : MonoBehaviour { protected virtual void Awake() {} protected virtual void GetSpriteRenderers() {} }')
        dump = '''public class Leaf : Base
{
}
public class Base : MonoBehaviour
{
 // RVA: 0x10 Offset: 0x10 VA: 0x1010 Slot: 12
 protected virtual void Awake() { }
 // RVA: 0x20 Offset: 0x20 VA: 0x1020 Slot: 13
 protected virtual void GetSpriteRenderers() { }
}
'''
        layout = 'struct Il2CppClass_1 { void* image; };\nstruct Il2CppClass_2 { void* hierarchy; };\nstruct VirtualInvokeData { Il2CppMethodPointer methodPtr; const MethodInfo* method; };\nstruct Leaf_VTable {\n'
        layout += '\n'.join('VirtualInvokeData _' + str(n) + '_' + ('GetSpriteRenderers' if n == 13 else 'unknown') + ';' for n in range(14)) + '\n};'
        awake = 'void FUN_1010(longlong *param_1) {\n(**(code **)(*param_1 + 0xf0))(param_1,*(undefined8 *)(*param_1 + 0xf8));\n}'
        target = 'void FUN_1020(void) { return; }'
        primary = {'functions': {'0x1010': {'name': 'FUN_1010', 'entry_point': '1010', 'decompiled_code': awake, 'callee_count': 0, 'callees': []},
                                 '0x1020': {'name': 'FUN_1020', 'entry_point': '1020', 'decompiled_code': target, 'callee_count': 0, 'callees': []}}}
        self.proof = {'schema': 2, 'sourcePrefab': 'actor.prefab', 'sourcePrefabSha256': self.sha(self.prefab), 'imageBase': '0x1000',
                      'runtimeClassBinding': {'kind': 0, 'className': 'Leaf'},
                      'scriptChain': [{'path': n + '.cs', 'sha256': self.sha(self.root / (n + '.cs'))} for n in ('Leaf', 'Base')], 'inputs': {},
                      'methods': [{'method': 'Base$$Awake', 'address': '0x1010', 'primary': 'primary', 'codeSha256': hashlib.sha256(awake.encode()).hexdigest(),
                                   'selfVirtualSites': [{'slot': 13, 'method': 'GetSpriteRenderers', 'target': '0x1020', 'targetMethod': 'Base$$GetSpriteRenderers'}]},
                                  {'method': 'Base$$GetSpriteRenderers', 'address': '0x1020', 'primary': 'primary', 'codeSha256': hashlib.sha256(target.encode()).hexdigest()}]}
        catalog = [{'id': 0, 'assets': {'rootClass': {'className': 'Leaf', 'script': 'Leaf.cs', 'scriptGuid': '1' * 32, 'componentFileId': 3, 'rootGameObjectFileId': 1},
                                       'loader': {'runtime': {'prefab': 'actor.prefab', 'sha256': self.sha(self.prefab)}}}}]
        metadata = {'ScriptMethod': [{'Name': 'Base$$Awake', 'Address': 16}, {'Name': 'Base$$GetSpriteRenderers', 'Address': 32}]}
        for name, data in [('catalog', catalog), ('dump', dump), ('methodMap', metadata), ('typeLayout', layout), ('primary', primary)]:
            path = self.write(name, data)
            self.proof['inputs'][name] = {'path': name, 'sha256': self.sha(path)}
        self.clip = self.root / 'idle.anim'
        table = '  m_ClipBindingConstant:\n    genericBindings:\n'
        self.clips = {'idle': {'curves': []}}
        for path in ('MissingCircle', 'MissingCircle_1'):
            table += '\n    - serializedVersion: 2\n      path: ' + str(zlib.crc32(path.encode())) + '\n      attribute: ' + str(zlib.crc32(b'm_Color.a')) + '\n      typeID: 212\n      script: {fileID: 0}\n      isPPtrCurve: 0\n      isIntCurve: 0\n      isSerializeReferenceCurve: 0\n      customType: 0\n'
            self.clips['idle']['curves'].append({'kind': 'float', 'path': path, 'sourceBindingPath': path, 'classID': 212, 'scriptFileId': 0, 'attribute': 'm_Color.a', 'keys': [{'time': 0, 'value': 1}]})
        self.clip.write_text(table, encoding='utf-8')

    @staticmethod
    def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()

    def write(self, name, value):
        path = self.root / name
        path.write_text(value if isinstance(value, str) else json.dumps(value), encoding='utf-8', newline='\n')
        return path

    def audit(self):
        return animators.hierarchy_audit(self.write('audit.json', self.proof), self.root, self.prefab, lambda p: p.read_text(encoding='utf-8'))

    def unbound(self):
        return animators.unbound_bindings(animation.documents(self.prefab.read_text()), [{'path': ''}], self.clips, {'idle': self.clip}, {'idle': ''}, self.root, self.prefab, None,
            lambda p: p.read_text(encoding='utf-8'), animation.field, animation.required, animation.reference, animation.section, self.write('audit.json', self.proof))

    def test_closed_virtual_and_exact_color_keys(self):
        before = deepcopy(self.clips)
        records, proof = self.unbound()
        self.assertEqual(len(records), 2)
        self.assertEqual(self.clips, before)
        self.assertEqual(proof['startupHierarchyAudit']['audit']['selfVirtualSites'][0]['slot'], 13)
        self.assertNotIn(str(self.root), json.dumps(proof))

    def test_wrong_virtual_slot(self):
        self.proof['methods'][0]['selfVirtualSites'][0]['slot'] = 12
        with self.assertRaisesRegex(ValueError, 'virtual slot/layout differs'): self.audit()

    def test_wrong_virtual_target(self):
        self.proof['methods'][0]['selfVirtualSites'][0]['target'] = '0x1010'
        with self.assertRaisesRegex(ValueError, 'virtual resolved target differs'): self.audit()

    def test_wrong_target_body_hash(self):
        self.proof['methods'][1]['codeSha256'] = '0' * 64
        with self.assertRaisesRegex(ValueError, 'startup method body differs'): self.audit()

    def test_color_class_and_script_are_not_guessed(self):
        for field, wrong in [('classID', 1), ('scriptFileId', 1), ('attribute', 'm_Color.r')]:
            with self.subTest(field=field):
                old = self.clips['idle']['curves'][0][field]; self.clips['idle']['curves'][0][field] = wrong
                with self.assertRaisesRegex(ValueError, 'unsupported absent'): self.unbound()
                self.clips['idle']['curves'][0][field] = old

    def test_binding_flags_are_exact(self):
        original = self.clip.read_text()
        for flag in ('isPPtrCurve', 'isIntCurve', 'isSerializeReferenceCurve', 'customType'):
            with self.subTest(flag=flag):
                self.clip.write_text(original.replace(flag + ': 0', flag + ': 1', 1))
                with self.assertRaisesRegex(ValueError, 'identity is not proven'): self.unbound()
        self.clip.write_text(original)

    def test_existing_path_crc_is_not_waived(self):
        self.clips['idle']['curves'][0]['sourceBindingPath'] = ''
        with self.assertRaisesRegex(ValueError, 'identity is not proven'): self.unbound()


if __name__ == '__main__': unittest.main()
