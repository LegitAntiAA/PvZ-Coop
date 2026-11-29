import unittest
import export_base_fixed41 as policy

class FixedCertificates(unittest.TestCase):
    def test_inheritance_and_unknown_override(self):
        plant=('', '', [(0x1804cd110,19,'protected virtual void FixedUpdate() { }')])
        types={'Plant':plant,'Child':('', 'Plant', [])}
        self.assertEqual(policy.effective_fixed(types,'Child'),0x1804cd110)
        for slot,signature in [(19,'protected override void FixedUpdate() { }'),(None,'private void FixedUpdate() { }'),(20,'protected override void FixedUpdate() { }')]:
            types['Child']=('', 'Plant',[(0x180000111,slot,signature)])
            self.assertNotIn(policy.effective_fixed(types,'Child'),policy.CERTIFICATES)
        types['Child']=('', 'Plant',[(0x1804cd110,19,'int FixedUpdate() { }')])
        self.assertIsNone(policy.effective_fixed(types,'Child'))
        types['Child']=('', 'Plant',[plant[2][0],plant[2][0]])
        self.assertIsNone(policy.effective_fixed(types,'Child'))
        types['Child']=None
        self.assertIsNone(policy.effective_fixed(types,'Child'))
        self.assertIsNone(policy.effective_fixed(types,'Missing'))

    def test_cycle_is_rejected(self):
        with self.assertRaises(ValueError):policy.effective_fixed({'A':('','B',[]),'B':('','A',[])},'A')

    @staticmethod
    def block(ops):return 'ISIL:\n'+'\n'.join('\t%03d %s'%(i+1,op) for i,op in enumerate(ops))

    def test_mandatory_entry_base_call(self):
        good=['Move rbx, rcx','Move rdx, 0','Call Plant.FixedUpdate, rcx, rdx','Return']
        policy.certify_prefix(self.block(good),'Plant')
        bad=[['Return']+good,
             ['Move [rbx+32], 1']+good,
             ['Call SomeActor.Mutate, rcx, rdx']+good,
             ['Move rcx, 0']+good,
             ['Move rbx, rcx','Move rcx, rbx','Move rbx, 0','Move rdx, 0','Call Plant.FixedUpdate, rcx, rdx'],
             ['Move rbx, rcx','Move rcx, rbx','Move rdx, 1','Call Plant.FixedUpdate, rcx, rdx'],
             ['Move rbx, rcx','Compare [rbx+8], 0','JumpIfNotEqual {5}','Move rdx, 0','Call Plant.FixedUpdate, rcx, rdx'],
             ['Move rbx, rcx','Compare [0x183000001], 0','JumpIfNotEqual {6}','Move rcx, rbx','Move rdx, 0','Call Plant.FixedUpdate, rcx, rdx'],
             ['Move rbx, rcx','Compare [0x183000001], 0','JumpIfNotEqual {1}','Move rcx, rbx','Move rdx, 0','Call Plant.FixedUpdate, rcx, rdx'],
             ['Compare [0x183000001], 0','JumpIfNotEqual {4}','Move rbx, rcx','Move rcx, rbx','Move rdx, 0','Call Plant.FixedUpdate, rcx, rdx'],
             good+['Call Plant.FixedUpdate, rcx, rdx']]
        for ops in bad:
            with self.subTest(ops=ops),self.assertRaises(ValueError):policy.certify_prefix(self.block(ops),'Plant')

    def test_metadata_prologue_restores_this(self):
        good=['Move rsi, rcx','Compare [0x183000001], 0','JumpIfNotEqual {7}',
              'LoadAddress rcx, [0x183000002]','Call "il2cpp_codegen_initialize_runtime_metadata", rcx, rdx, r8, r9',
              'Move [0x183000001], 1','Move rdx, 0','Move rcx, rsi','Call Plant.FixedUpdate, rcx, rdx']
        policy.certify_prefix(self.block(good),'Plant')
        good[7]='LoadAddress rcx, [0x183000002]'
        with self.assertRaises(ValueError):policy.certify_prefix(self.block(good),'Plant')

if __name__=='__main__':unittest.main()
