"""Actual LevelType8 basic Snow1..9; source extraction and narrow table extension."""
from pathlib import Path
import hashlib,json,re,struct
def _load(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def _sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def extract_basic_snow8(root,binary):
 root=Path(root);cache=root/'work/fusion/v41/automation/bulkcontent41/campaign'
 spawn=_load(cache/'spawner-primary.json')['functions']['0x180878DF0']['decompiled_code'].replace('\r','')
 setup=_load(cache/'board-defaults-primary.json')['functions']['0x180481860']['decompiled_code'].replace('\r','')
 scene=_load(root/'work/fusion/v41/levels-art/primary-functions.json')['functions']['0x1808E3E20']['decompiled_code'].replace('\r','')
 assert 'return 0x12;' in scene.split('  case 8:',1)[1].split('  case 10:',1)[0]
 assert '+ 0x9c) == 8)'in setup and '+ 0x98) != 9)'in setup and 'goto switchD_1804824c0_caseD_90;'in setup
 boss=setup.split('switchD_1804824c0_caseD_90:',1)[1].split('break;',1)[0]
 for token in ['(param_1 + 0x296) = 1','(param_1 + 0x1cf) = 0','(param_1 + 0x29d) = 1','(param_1 + 0x26b) = 1']:assert token in boss
 data=Path(binary).read_bytes();assert hashlib.sha256(data).hexdigest()=='5b2399a1b38668cdb43a7bc0377932a1a8c19c286b9809e350a1aaa83f95d671'
 nt=struct.unpack_from('<I',data,60)[0];count=struct.unpack_from('<H',data,nt+6)[0];st=nt+24+struct.unpack_from('<H',data,nt+20)[0]
 def offset(rva):
  for i in range(count):
   vs,va,rs,raw=struct.unpack_from('<IIII',data,st+i*40+8)
   if va<=rva<va+max(vs,rs):return raw+rva-va
  raise ValueError('source RVA missing')
 table=struct.unpack_from('<9I',data,offset(0x8e5c4c));waves=[]
 for target in table:
  at=offset(target);assert data[at]==0xb8 and data[at+5]==0xc3;waves.append(struct.unpack_from('<I',data,at+1)[0])
 assert waves==[10,10,20,20,30,30,40,40,40]
 conveyor=_load(root/'work/fusion/v41/automation/next-campaign41/proof/convey-primary.raw.json')['functions']['0x1807b2a00']['decompiled_code'].replace('\r','')
 branch=conveyor.split('  case 8:',1)[1].split('  case 9:',1)[0];assert 'if (iVar9 != 9)'in branch and '0x40400000'in branch
 belt=[int(x,0)for x in re.findall(r'FUN_180002f80\(lVar5,(0x[0-9a-f]+|[0-9]+),DAT_183515dc8\)',branch)];belt.append(int(re.search(r'uVar8 = (0x[0-9a-f]+|[0-9]+);',branch)[1],0));assert belt==[35,38,33,37,36,39]
 records=[]
 for level in range(1,10):
  branch=spawn.split('  case '+str(level)+':',1)[1];branch=re.split(r'^  (?:case|default)',branch,1,flags=re.M)[0]
  roster=[int(x,0)for x in re.findall(r'FUN_180002f80\(lVar4,(0x[0-9a-f]+|[0-9]+),DAT_1834cea28\)',branch)];roster.append(int(re.search(r'uVar5 = (0x[0-9a-f]+|[0-9]+);',branch)[1],0))
  records.append({'mode':8,'level':level,'scene':18,'rows':5,'columns':10,'maximumWaves':waves[level-1],'base':0,'roster':roster,'conveyor':belt if level==9 else [],'registered':False,'sun':300,'money':3000,'firstWave':15,'snowBoss':level==9,'conveyorInterval':3 if level==9 else 6})
 return records,{'binarySha256':hashlib.sha256(data).hexdigest(),'waveJumpTableRva':'0x8e5c4c','waveTargets':[hex(x)for x in table],'waveCount':waves,'bossSpawnX':struct.unpack_from('<f',data,offset(0x2a9cc78))[0],'bossSpawnXBytes':data[offset(0x2a9cc78):offset(0x2a9cc78)+4].hex()}
def append_basic_snow8_table(text,records):
 if '// BEGIN ACTUAL BASIC SNOW8 1..9' in text:raise ValueError('basic Snow already emitted')
 assert len(records)==9 and [r['level']for r in records]==list(range(1,10))
 block=['// BEGIN ACTUAL BASIC SNOW8 1..9','constexpr FusionCampaign41SetupOp mode8BasicSnow9Setup41[]={{Field::snowBoss,Operation::Assign,1},{Field::CardBank,Operation::Assign,0},{Field::disableSelectCard,Operation::Assign,1},{Field::isConvey,Operation::Assign,1},{Field::ConveyorInterval,Operation::Assign,3}};']
 for r in records:block.append('constexpr uint16_t m8l'+str(r['level'])+'Roster[] = {'+','.join(map(str,r['roster']))+'};')
 block+=['constexpr uint16_t m8l9Conveyor[] = {'+','.join(map(str,records[8]['conveyor']))+'};','// END ACTUAL BASIC SNOW8 1..9']
 needle='const FusionCampaign41Descriptor descriptors[] = {';assert text.count(needle)==1;text=text.replace(needle,'\n'.join(block)+'\n'+needle,1)
 rows=[]
 for r in records:
  k=r['level'];rows.append('{{8,'+str(k)+'},18,5,10,'+str(r['maximumWaves'])+',0,m8l'+str(k)+'Roster,'+('m8l9Conveyor,mode8BasicSnow9Setup41'if k==9 else '{},{}')+',false},')
 needle='{{8,10},';assert text.count(needle)==1;return text.replace(needle,'\n'.join(rows)+'\n'+needle,1)
