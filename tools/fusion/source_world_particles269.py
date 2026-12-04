"""Source-exact extended particle metadata for native Tod: gradients, ranges, burst, speed lifetime."""
import hashlib,json,math,pathlib,re,shutil,subprocess,sys
from source_particle_png import crop_png
sys.dont_write_bytecode=True
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import export_animation as e
from source_trails360 import trail_profile, projected_edge

def block(text,key):
 m=re.search(r'^( +)'+re.escape(key)+r':[^\n]*\n',text,re.M)
 if not m:return ''
 end=len(text);indent=len(m[1])
 for z in re.finditer(r'^( +)\S',text[m.end():],re.M):
  if len(z[1])<=indent and not text[m.end()+z.start():].lstrip().startswith('-'):end=m.end()+z.start();break
 return text[m.end():end]
def constant(text,key):
 b=block(text,key)
 if not b or int(e.required(b,'minMaxState'))!=0:raise ValueError('unsupported nonconstant '+key)
 x=float(e.required(b,'scalar'))
 if not math.isfinite(x):raise ValueError('nonfinite '+key)
 return x

def range_value(text,key):
 b=block(text,key);mode=int(e.required(b,'minMaxState'))
 if mode not in (0,3):raise ValueError('unsupported initial range '+key)
 hi=float(e.required(b,'scalar'));lo=float(e.required(b,'minScalar')) if mode==3 else hi
 if not all(math.isfinite(v) and v>=0 for v in [lo,hi]):raise ValueError('invalid initial range '+key)
 if lo>hi:lo,hi=hi,lo
 return [lo,hi]

def scalar_curve(text,curve_name='maxCurve'):
 mode=int(e.required(text,'minMaxState'));scale=float(e.required(text,'scalar'))
 if mode==0:return [[0,scale,0,0],[1,scale,0,0]]
 if mode not in (1,2):raise ValueError('unsupported speed curve mode')
 keys=[]
 for b in re.split(r'^        - serializedVersion: 3\n',block(text,curve_name),flags=re.M)[1:]:
  if int(e.required(b,'weightedMode')):raise ValueError('weighted speed curve unsupported')
  keys.append([float(e.required(b,k))*(scale if k!='time' else 1) for k in ['time','value','inSlope','outSlope']])
 if len(keys)<2 or keys[0][0]<0 or keys[-1][0]>1 or any(not math.isfinite(v) for k in keys for v in k):raise ValueError('invalid source scalar curve')
 if keys[0][0]>0:keys.insert(0,[0,keys[0][1],0,0])
 if keys[-1][0]<1:keys.append([1,keys[-1][1],0,0])
 return keys

def velocity_curve(text):
 for name in ['orbitalX','orbitalY','orbitalOffsetX','orbitalOffsetY','orbitalOffsetZ','radial']:
  if constant(text,name)!=0:raise ValueError('nonzero velocity axis/orbit needs native vector adapter '+name)
 return scalar_curve(block(text,'speedModifier'))

def color_curve(text):
 g=block(text,'gradient')
 if int(e.required(g,'minMaxState'))!=1:raise ValueError('unsupported color-over-lifetime mode')
 g=block(g,'maxGradient')
 mode=int(e.required(g,'m_Mode'))
 if mode not in (0,1,2):raise ValueError('unsupported source gradient interpolation')
 c=[];a=[]
 for i in range(int(e.required(g,'m_NumColorKeys'))):
  v=e.vector(g,'key'+str(i));c.append([int(e.required(g,'ctime'+str(i)))/65535,v['r'],v['g'],v['b']])
 for i in range(int(e.required(g,'m_NumAlphaKeys'))):
  v=e.vector(g,'key'+str(i));a.append([int(e.required(g,'atime'+str(i)))/65535,v['a']])
 def sample(keys,t,n):
  if t<=keys[0][0]:return keys[0][n]
  for before,after in zip(keys,keys[1:]):
   if t<after[0] or mode!=1 and t==after[0]:
    if after[0]<=before[0]:raise ValueError('non-increasing source gradient time')
    if mode==1:return before[n]
    f=(t-before[0])/(after[0]-before[0]);return before[n]+(after[n]-before[n])*f
  return keys[-1][n]
 if not c or not a or len(c)>8 or len(a)>8:raise ValueError('invalid source gradient')
 return [[t]+[sample(c,t,i) for i in [1,2,3]]+[sample(a,t,1)] for t in sorted({0.,1.}|{v[0] for v in c+a})]

def initial_color(text):
 mode=int(e.required(text,'minMaxState'))
 if mode not in (0,2):raise ValueError('initial gradient/time color needs birth-time adapter')
 colors=[e.vector(text,'maxColor')] if mode==0 else [e.vector(text,'minColor'),e.vector(text,'maxColor')]
 if any(set(c)!={'r','g','b','a'} or any(not math.isfinite(v) or v<0 or v>64 for v in c.values()) for c in colors):raise ValueError('invalid initial source RGBA color')
 return colors

def sprite_sequence(uv):
 """Resolve every serialized frame; never silently discard null/malformed frames."""
 entries=[v.strip()for v in re.findall(r'^ *- sprite: *(.*)$',block(uv,'sprites'),re.M)]
 if not entries or len(entries)>16:raise ValueError('invalid source particle sprite sequence')
 refs=[]
 for entry in entries:
  if entry=='{fileID: 0}':raise ValueError('source particle explicit null Sprite requires original engine image-binding proof')
  match=re.fullmatch(r'\{fileID: 21300000, guid: ([0-9a-f]{32}), type: 2\}',entry)
  if not match:raise ValueError('unsupported source particle sprite reference '+entry)
  refs.append(match[1])
 return refs


def pad_sprite(path,w,h,lw,lh,pivot,offset):
 import struct,zlib,binascii
 cx,cy=pivot['x']*lw,pivot['y']*lh
 nw,nh=math.ceil(2*max(cx,lw-cx)),math.ceil(2*max(cy,lh-cy))
 ox=round(nw/2-cx+offset['x']);oy=round(nh/2+cy-offset['y']-h)
 if min(ox,oy)<0 or ox+w>nw or oy+h>nh:raise ValueError('source sprite trim outside restored canvas')
 if nw==w and nh==h and ox==0 and oy==0:return w,h
 raw=path.read_bytes();data=bytearray();pos=8
 while pos<len(raw):
  n=struct.unpack_from('>I',raw,pos)[0]
  if raw[pos+4:pos+8]==b'IDAT':data+=raw[pos+8:pos+8+n]
  pos+=n+12
 d=zlib.decompress(data)
 if len(d)!=(w*4+1)*h or any(d[y*(w*4+1)] for y in range(h)):raise ValueError('invalid source sprite crop for canvas')
 canvas=bytearray((nw*4+1)*nh)
 for y in range(h):canvas[(y+oy)*(nw*4+1)+1+ox*4:(y+oy)*(nw*4+1)+1+(ox+w)*4]=d[y*(w*4+1)+1:(y+1)*(w*4+1)]
 def chunk(k,d):return struct.pack('>I',len(d))+k+d+struct.pack('>I',binascii.crc32(k+d)&0xffffffff)
 path.write_bytes(b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',nw,nh,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(canvas,9))+chunk(b'IEND',b''))
 return nw,nh


def pack_frames(output,frames,result):
 import struct,zlib,binascii
 w,h=max(f['width'] for f in frames),max(f['height'] for f in frames)
 if any(f['pixelsPerUnit']!=frames[0]['pixelsPerUnit'] for f in frames):raise ValueError('source sprite sequence PPU differs')
 decoded=[]
 for frame in frames:
  raw=(output/frame['texture']).read_bytes();data=bytearray();pos=8
  while pos<len(raw):
   n=struct.unpack_from('>I',raw,pos)[0]
   if raw[pos+4:pos+8]==b'IDAT':data+=raw[pos+8:pos+8+n]
   pos+=n+12
  d=zlib.decompress(data)
  fw,fh=frame['width'],frame['height']
  if len(d)!=(fw*4+1)*fh or any(d[y*(fw*4+1)] for y in range(fh)):raise ValueError('invalid lossless source frame crop')
  canvas=bytearray((w*4+1)*h);ox,oy=(w-fw)//2,(h-fh)//2
  for y in range(fh):canvas[(y+oy)*(w*4+1)+1+ox*4:(y+oy)*(w*4+1)+1+(ox+fw)*4]=d[y*(fw*4+1)+1:(y+1)*(fw*4+1)]
  decoded.append(canvas)
 pixels=b''.join(b'\0'+b''.join(d[y*(w*4+1)+1:(y+1)*(w*4+1)] for d in decoded) for y in range(h))
 def chunk(k,d):return struct.pack('>I',len(d))+k+d+struct.pack('>I',binascii.crc32(k+d)&0xffffffff)
 raw=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',w*len(frames),h,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(pixels,9))+chunk(b'IEND',b'')
 path=output/'textures'/('sheet-'+hashlib.sha256(raw).hexdigest()[:16]+'.png');path.write_bytes(raw)
 result.update(texture=path.relative_to(output).as_posix(),textureSha256=hashlib.sha256(raw).hexdigest(),width=w*len(frames),height=h,frameWidth=w)


def signed_range(text,key):
 b=block(text,key);mode=int(e.required(b,'minMaxState'))
 if mode not in (0,3):raise ValueError('unsupported source signed range '+key)
 hi=float(e.required(b,'scalar'));lo=float(e.required(b,'minScalar')) if mode==3 else hi
 if not all(math.isfinite(v) for v in [lo,hi]):raise ValueError('nonfinite signed range')
 return sorted([lo,hi])

def range_curve(text):
 mode=int(e.required(text,'minMaxState'))
 if mode in (0,3):
  hi=float(e.required(text,'scalar'));lo=float(e.required(text,'minScalar')) if mode==3 else hi;lo,hi=sorted([lo,hi])
  return [[[0,lo,0,0],[1,lo,0,0]],[[0,hi,0,0],[1,hi,0,0]]]
 if mode==1:
  curve=scalar_curve(text);return [curve,curve]
 if mode==2:return [scalar_curve(text,'minCurve'),scalar_curve(text,'maxCurve')]
 raise ValueError('unsupported force/rotation curve mode')

def collision_profile(text):
 if int(e.required(text,'type'))!=0 or int(e.required(text,'collisionMode'))!=0 or float(e.required(text,'colliderForce'))!=0:
  raise ValueError('only source Plane/3D collision without rigid-body force supported')
 planes=re.findall(r'fileID: (-?\d+)',block(text,'m_Planes'))
 if not planes or any(int(x)!=0 for x in planes):raise ValueError('collision needs actual runtime row-plane binding; prefab external planes unsupported')
 if int(e.required(text,'collisionMessages'))!=1 or int(e.required(text,'interiorCollisions'))!=0:raise ValueError('unsupported source collision callback/interior mode')
 out={'type':0,'mode':0,'planeBinding':'sourceZombieRowPlane','colliderForce':0,'collisionMessages':True,
      'damping':constant(text,'m_Dampen'),'bounce':constant(text,'m_Bounce'),'lifetimeLoss':constant(text,'m_EnergyLossOnCollision'),
      'minimumSpeed':float(e.required(text,'minKillSpeed')),'maximumSpeed':float(e.required(text,'maxKillSpeed')),'radiusScale':float(e.required(text,'radiusScale')),
      'callback':'ZombieHead.OnParticleCollision: stop RotationOverLifetime/emission, bounce=0 after first contact',
      'sourceCallback':'0x1803F58E0','sourcePlaneAssignment':'Zombie.AnimLoseActive 0x18037EF60, Board.plane[row]/planeRoof[row]'}
 if any(not math.isfinite(out[k]) or not 0<=out[k]<=1 for k in ['damping','bounce','lifetimeLoss']):raise ValueError('invalid collision response')
 if not 0<=out['minimumSpeed']<=out['maximumSpeed']<=10000 or not 0<=out['radiusScale']<=10:raise ValueError('invalid collision speed/radius')
 return out

def force_curves(text):
 return {'axes':[range_curve(block(text,k)) for k in ['x','y','z']],'world':bool(int(e.required(text,'inWorldSpace'))),'randomizePerFrame':bool(int(e.required(text,'randomizePerFrame')))}

def rotation_curve(text):
 if e.required(text,'separateAxes')!='0':raise ValueError('source3D rotation over lifetime unsupported')
 return range_curve(block(text,'curve'))


def source41_identity_factory_pose(config_path, assets, prefab, source_id):
 config_path=pathlib.Path(config_path);config=json.loads(config_path.read_text(encoding='utf-8'))
 expected={44:('StarSplat','Resources/particle/prefabs/StarSplat.prefab'),116:('LightRedSplat','Resources/particle/prefabs/LightRedSplat.prefab')}
 if config.get('schema')!=1 or config.get('sourceVersion')!='4.1' or config.get('profile')!='source41-next3-identity-factories' or source_id not in expected:raise ValueError('unsupported source41 identity factory owner')
 def pinned(name):
  row=config['inputs'][name];path=pathlib.Path(row['path']);path=path if path.is_absolute()else config_path.parent/path;raw=path.read_bytes()
  if hashlib.sha256(raw).hexdigest()!=row['sha256']:raise ValueError('source41 identity evidence hash differs: '+name)
  return raw.decode('utf-8-sig')if name=='enumScript'else json.loads(raw)
 records=[r for r in config['records']if r['kind']==source_id]
 if len(records)!=1:raise ValueError('source41 identity owner missing/duplicate')
 row=records[0];name,path=expected[source_id]
 if row['enumName']!=name or row['sourcePrefab']!=prefab or prefab!=path or row['sourcePrefabSha256']!=hashlib.sha256((assets/prefab).read_bytes()).hexdigest():raise ValueError('source41 identity source binding differs')
 if not re.search(r'^\s*'+re.escape(name)+r'\s*=\s*'+str(source_id)+r',?\s*$',pinned('enumScript'),re.M):raise ValueError('source41 identity enum differs')
 metadata=pinned('methodMap');base=0x180000000;codes={};checked=[]
 expected_methods={0x1804ca480,0x1804c9ff0,0x180753380,0x180c68650,0x18071b1c0,0x18044ea20,0x180423ce0,0x180423bb0,0x1804241a0,0x180424080}
 if {int(m['address'],16)for m in config['methods']}!=expected_methods or len(config['methods'])!=len(expected_methods):raise ValueError('source41 identity method closure differs')
 for method in config['methods']:
  va=int(method['address'],16);body=next((b for a,b in pinned(method['primary'])['functions'].items()if int(a,16)==va),None)
  if not body or int(body['entry_point'],16)!=va or hashlib.sha256(body['decompiled_code'].encode()).hexdigest()!=method['codeSha256'] or not any(m['Address']+base==va and m['Name']==method['method']for m in metadata['ScriptMethod']):raise ValueError('source41 identity primary body/RVA differs')
  codes[va]=body['decompiled_code'];checked.append({k:v for k,v in method.items()if k!='primary'})
 for pointer,value in [(0x18351d278,'Particle/Prefabs/'),(0x1834f0190,'StarSplat')]:
  if not any(m['Address']+base==pointer and m['Value']==value for m in metadata['ScriptString']):raise ValueError('source41 identity loader string differs')
 if not any(m['Address']+base==0x1834d3740 and m['Name']=='UnityEngine.Quaternion_TypeInfo'for m in metadata['ScriptMetadata']):raise ValueError('source41 identity quaternion metadata differs')
 if not any(m['Address']+base==0x183500fb8 and m['Name']=='Method$Core.Lawnf.GetDict<ParticleType, GameObject>()'for m in metadata['ScriptMetadataMethod']):raise ValueError('source41 identity loader generic type differs')
 if not all(s in codes[0x180753380]for s in ('FUN_180c68650(DAT_18351d278,1,DAT_183500fb8)','(param_1 + 0x50) = uVar6')) or not all(s in codes[0x1804c9ff0]for s in ('+ 0x100)','(lVar4 + 0x50)','FUN_180c9b470')):raise ValueError('source41 identity dictionary loader differs')
 if not all(s in codes[0x18071b1c0]for s in ('DAT_1834f0190','(lVar1 + 0x180) = uVar2')):raise ValueError('source41 identity array loader differs')
 create=codes[0x18044ea20];manager=codes[0x1804ca480]
 if not all(s in create for s in ('DAT_1834d3740','FUN_180c9b370(uVar5,&local_38,&local_28,uVar4','local_28 = uVar2','uStack_20 = uVar3')):raise ValueError('source41 identity direct birth pose differs')
 if not all(s in manager for s in ('DAT_1834d3740','FUN_1827e5ee0(lVar7,&local_58,&local_48,0)','FUN_1827e7220(lVar7,&local_58,0)','if (param_6 == 0.0)','100 < iVar5')):raise ValueError('source41 identity pooled reset differs')
 for va in (0x1804241a0,0x180424080):
  if 'FUN_18044ea20(0x2c,'not in codes[va] or any(s in codes[va]for s in ('FUN_1827e7420','FUN_1827c2ff0')):raise ValueError('source41 identity Star caller differs')
 for va in (0x180423ce0,0x180423bb0):
  if not re.search(r'FUN_1804ca480\(lVar1,0x74,.*?,1,0,0\)',codes[va])or any(s in codes[va]for s in ('FUN_1827e7420','FUN_1827c2ff0')):raise ValueError('source41 identity Jala caller/scale differs')
 q={'x':0.,'y':0.,'z':0.,'w':1.}
 return q,{'sourceVersion':'4.1','method':'CreateParticle.SetParticle'if source_id==44 else'ParticleManager.SetParticle','factoryAddress':'0x18044ea20'if source_id==44 else'0x1804ca480','sourceKind':source_id,'effectiveQuaternion':q,'scalePolicy':'authored prefab preserved; pooled116 resets captured prefab scale and caller multiplier0','parent':'Board.transform','sourceBinarySha256':config['sourceBinarySha256'],'profileSha256':hashlib.sha256(config_path.read_bytes()).hexdigest(),'primaryBodies':checked,'runtimeBoundary':'source116 pool reuse/reset/drop threshold retained as provenance, native particle pooling/birth order/Unity shader equivalence NOT verified; native10ms projection and original serialized modules retained'}


def source41_garlic57_factory_pose(config_path,assets,prefab,source_id):
 path=pathlib.Path(config_path);raw=path.read_bytes();config=json.loads(raw)
 if source_id!=57 or prefab!='Resources/particle/prefabs/Splat_white.prefab' or config.get('schema')!=1 or config.get('profile')!='source41-garlic57-pooled-identity' or config.get('sourceVersion')!='4.1':raise ValueError('unsupported source41 Garlic57 factory owner')
 if config.get('sourceBinarySha256')!='5b2399a1b38668cdb43a7bc0377932a1a8c19c286b9809e350a1aaa83f95d671':raise ValueError('source41 Garlic57 source version differs')
 if config['sourcePrefab']!=prefab or config['sourcePrefabSha256']!='d465d3dac37998648c733c99e220809d20872361d7e1f579c344d819130d8398' or hashlib.sha256((assets/prefab).read_bytes()).hexdigest()!=config['sourcePrefabSha256']:raise ValueError('source41 Garlic57 prefab identity differs')
 def pinned(name):
  row=config['inputs'][name];p=pathlib.Path(row['path']);p=p if p.is_absolute()else path.parent/p;b=p.read_bytes()
  if hashlib.sha256(b).hexdigest()!=row['sha256']:raise ValueError('source41 Garlic57 evidence hash differs')
  return b.decode('utf-8-sig')if name=='enumScript'else json.loads(b)
 if not re.search(r'^\s*Splat_white\s*=\s*57,?\s*$',pinned('enumScript'),re.M):raise ValueError('source41 Garlic57 enum differs')
 metadata=pinned('methodMap');codes={};expected={0x1804ca480,0x1804c9ff0,0x180753380,0x180c68650,0x1804239b0,0x180423890}
 if len(config['methods'])!=6 or {int(m['address'],16)for m in config['methods']}!=expected:raise ValueError('source41 Garlic57 factory closure differs')
 for row in config['methods']:
  va=int(row['address'],16);b=next((b for a,b in pinned(row['primary'])['functions'].items()if int(a,16)==va),None)
  if not b or int(b['entry_point'],16)!=va or hashlib.sha256(b['decompiled_code'].encode()).hexdigest()!=row['codeSha256'] or not any(m['Address']+0x180000000==va and m['Name']==row['method']for m in metadata['ScriptMethod']):raise ValueError('source41 Garlic57 primary body differs')
  codes[va]=b['decompiled_code']
 if not any(m['Address']+0x180000000==0x18351d278 and m['Value']=='Particle/Prefabs/'for m in metadata['ScriptString']):raise ValueError('source41 Garlic57 loader prefix differs')
 if not any(m['Address']+0x180000000==0x183500fb8 and m['Name']=='Method$Core.Lawnf.GetDict<ParticleType, GameObject>()'for m in metadata['ScriptMetadataMethod']):raise ValueError('source41 Garlic57 generic loader differs')
 if not any(m['Address']+0x180000000==0x1834d3740 and m['Name']=='UnityEngine.Quaternion_TypeInfo'for m in metadata['ScriptMetadata']):raise ValueError('source41 Garlic57 quaternion metadata differs')
 if not all(s in codes[0x180753380]for s in ('FUN_180c68650(DAT_18351d278,1,DAT_183500fb8)','(param_1 + 0x50) = uVar6')) or not all(s in codes[0x1804c9ff0]for s in ('+ 0x100)','(lVar4 + 0x50)','FUN_180c9b470')):raise ValueError('source41 Garlic57 dictionary route differs')
 if not all(s in codes[0x180c68650]for s in ('FUN_181b99180','FUN_181b98af0','FUN_1819aeaa0','FUN_180cc7ec0','FUN_181474000')):raise ValueError('source41 Garlic57 enum/name/resource dictionary body differs')
 manager=codes[0x1804ca480]
 if not all(s in manager for s in ('DAT_1834d3740','FUN_1827e5ee0(lVar7,&local_58,&local_48,0)','FUN_1827e7220(lVar7,&local_58,0)','if (param_6 == 0.0)','100 < iVar5')):raise ValueError('source41 Garlic57 pooled reset differs')
 for va,receiver in ((0x1804239b0,'lVar3'),(0x180423890,'lVar1')):
  if not re.search(r'FUN_1804ca480\('+receiver+r',0x39,',codes[va])or any(s in codes[va]for s in ('FUN_1827e7420','FUN_1827c2ff0')):raise ValueError('source41 Garlic57 hit caller differs')
 q={'x':0.,'y':0.,'z':0.,'w':1.}
 return q,{'sourceVersion':'4.1','sourceKind':57,'method':'ParticleManager.SetParticle','factoryAddress':'0x1804ca480','effectiveQuaternion':q,'scalePolicy':'captured prefab scale restored; caller scale0 preserves','sourceBinarySha256':config['sourceBinarySha256'],'profileSha256':hashlib.sha256(raw).hexdigest(),'primaryBodies':[{k:v for k,v in r.items()if k!='primary'}for r in config['methods']],'runtimeBoundary':'pooled source identity/scale binding proven; native10ms quantization, pooling/birth order and compiled shader parity not verified'}


def source41_miasma2_gray_profile(profile_path,assets,prefab,source_id,scope_ids,particle,renderer,mat,mt,shader,shaderpath):
 if profile_path is None:raise ValueError('source41 Miasma2 requires exact Gray material profile')
 raw=pathlib.Path(profile_path).read_bytes();profile=json.loads(raw);rows=profile.get('entries',[])
 if profile.get('schema')!=1 or len(rows)!=1:raise ValueError('source41 Miasma2 material scope differs')
 row=rows[0]
 if source_id!=7201 or scope_ids!=[198243736805655561] or prefab!='Resources/Particle/Prefabs/Miasma2.prefab' or row.get('sourceKind')!=7201 or row.get('ownerDomain')!='worldMiasmas41':raise ValueError('source41 Miasma2 exact owner differs')
 pins=[(assets/prefab,'bac66bd23779155957480a5669a0d37ce88d809b44433420f50933833d73cb0e'),(mat,'12ea9ed73c68bd8cde112274a7e536840d105720d9fb7b7856fe5aff8b66b455'),(shaderpath,'f5a9ba3ba9cb67b8bd627e6d81f3f00c082b56000292763333871abc7cd4640e')]
 if any(hashlib.sha256(p.read_bytes()).hexdigest()!=digest for p,digest in pins) or shader!='d260ed6423210714cb8a5c5952faa42a' or mat.relative_to(assets).as_posix()!='Resources/shaders/Gray.mat':raise ValueError('source41 Miasma2 material/prefab/shader SHA differs')
 if hashlib.sha256(particle.encode()).hexdigest()!='bc899f9603406310dac26f200d04a987f4ce582d634878eddf04ad9e59560c3e' or hashlib.sha256(renderer.encode()).hexdigest()!='2bbd0b3f090274b669e238d26565f19bb34c4e8f5e96c81d3a7a9cda20e5b7be':raise ValueError('source41 Miasma2 PS/renderer SHA differs')
 saved=block(mt,'m_SavedProperties');floats=block(saved,'m_Floats');colors=block(saved,'m_Colors');texture=block(block(saved,'m_TexEnvs'),'_MainTex')
 if float(e.required(floats,'_Brightness'))!=1 or float(e.required(floats,'_Transparent'))!=1 or colors.strip()not in ('','{}') or e.vector(texture,'m_Scale')!={'x':1.,'y':1.} or e.vector(texture,'m_Offset')!={'x':0.,'y':0.}:raise ValueError('source41 Miasma2 identity uniforms differ')
 main=assets/row['mainTexture']
 if row['mainTextureGuid']!='6084b58bbf745604781708d658f8a51d' or row['mainTextureGuid']not in e.required(texture,'m_Texture') or hashlib.sha256(main.read_bytes()).hexdigest()!=row['mainTextureSha256']:raise ValueError('source41 Miasma2 MainTex differs')
 return {'profileSha256':hashlib.sha256(raw).hexdigest(),'sourceShaderGuid':shader,'sourceShaderSha256':pins[2][1],'compiledGrayDecoded':False,'compiledGrayEquivalent':False,'mainTexture':row['mainTexture'],'mainTextureSha256':row['mainTextureSha256'],'textureRecolored':False,'sourceParticleFileId':198243736805655561,'sourceRendererFileId':199061268324235159,'policy':'same explicit native-alpha compatibility as existing Gray effects: original source PS/UV sprites and material uniforms retained; compiled Gray/HDR/depth pipeline not decoded or equivalent'}


def source41_ordinary7_gray_profile(profile_path,assets,prefab,source_id,scope_ids,particle,renderer,mat,mt,shader,shaderpath,factory_pose):
 if profile_path is None:raise ValueError('source41 Gray123 requires exact material profile')
 raw=pathlib.Path(profile_path).read_bytes();profile=json.loads(raw);expected={'sourceKind': 123, 'sourcePrefab': 'Resources/Particle/Prefabs/MelonSplat_magnet.prefab', 'sourcePrefabSha256': 'd86598f155d4bf4b26edb4b3643dd19fa05c52d0f000bd77df2ea6a36c73cad2', 'grayRenderers': [{'particleFileId': 198025901758691103, 'rendererFileId': 199985305603660343, 'particleSha256': '32994ffe1c384d1f0fe9ba953f6d37c6a9040a962a39354ce579e6a2c779a942', 'rendererSha256': 'df1f4ffca3a54d240815e7e69206a7ae61c2752bfd330d95c10e8f932e11e92e'}, {'particleFileId': 198977153420339851, 'rendererFileId': 199336590748365959, 'particleSha256': '9fa9d6a1a139e4e80ed851129c0e4c28a8229af90f2d55440b26fe367181de0c', 'rendererSha256': '430b732a4172aa62743a48d388c49d012d51408dc22638ec66ace80ac7c461a3'}, {'particleFileId': 198161607090078389, 'rendererFileId': 199002669891404536, 'particleSha256': '2fe09f07ccdadf561bde2bf351e460bcfbd723fa76ddc50b8a0ece0836a53316', 'rendererSha256': 'ae169f64db51e8cd76dd38b3804c21353641e43c5269ad0580e00a2f3b7a1d74'}, {'particleFileId': 198313026266067498, 'rendererFileId': 199621510681728303, 'particleSha256': '7800449cb74e398542939fdc0936022f4a51668e97f2432585b675a8e5a48776', 'rendererSha256': '24586c3f4afc76dc49a763caadae828a199436b12e33d54a03c32e733b84c54f'}, {'particleFileId': 198634108722742392, 'rendererFileId': 199302127217294661, 'particleSha256': 'a7b3492cac2680cee3995a4f5d1287d49094aeab49ec624cd4d6835407301a80', 'rendererSha256': '21be6f360fc88eb5b5da8428117d2ead778687d03d9f3169bda9b93cef31b5aa'}, {'particleFileId': 198642988549198181, 'rendererFileId': 199946936116752871, 'particleSha256': '2f2f76811641fcb0119cac87ba0b225616e9f3a3d70798a1110edc4ec4c737fe', 'rendererSha256': '427171a5ed64f6e640fa8ae2329f2a547a2328d8e541c0e83c2da5f4cc0a1d7c'}, {'particleFileId': 198918264173551851, 'rendererFileId': 199587397909062814, 'particleSha256': '837495d8a4da78b5b15d8613719cda665beefe855335cb6fd39d9ed1d88d885c', 'rendererSha256': 'c4efc6054862d937718c4374f3e9e2bbe85c21a2f827a79772765c05053ffef4'}, {'particleFileId': 198371939378208658, 'rendererFileId': 199694121525821480, 'particleSha256': 'fc244d28a98603de380c27cfac8fb53f058e39d3dd289a9f1997b3bdd923061e', 'rendererSha256': '517fc0fae34e3920a70d7acad22650587b3b89c2e3f0a4e56d2210b9f9f9674d'}, {'particleFileId': 198017697238300914, 'rendererFileId': 199733206282342372, 'particleSha256': '0873fd1689dc0bb8107040532c3264a178ac82e7bc1df3d2ed58a89a170898ab', 'rendererSha256': '2f87404921b775d0ecfed3a19a6f7c7e14d93374f04230da6f72d72a3593ea4c'}], 'material': 'Resources/shaders/Gray.mat', 'materialSha256': '12ea9ed73c68bd8cde112274a7e536840d105720d9fb7b7856fe5aff8b66b455', 'shader': 'Resources/shaders/gray.shader', 'shaderGuid': 'd260ed6423210714cb8a5c5952faa42a', 'shaderSha256': 'f5a9ba3ba9cb67b8bd627e6d81f3f00c082b56000292763333871abc7cd4640e', 'oldShaderGuid': '79945191b3adc964dab877b230232de0', 'oldShaderSha256': 'f5a9ba3ba9cb67b8bd627e6d81f3f00c082b56000292763333871abc7cd4640e', 'mainTexture': 'Resources/plants/peashooter/PeaShooter.png', 'mainTextureGuid': '6084b58bbf745604781708d658f8a51d', 'mainTextureSha256': '8ace702f8a4d0d59cccfdd961596c6a3290c64ef324fa1bfc2b97015f5d32ad2', 'policy': 'Root-approved exact123 native-alpha compatibility projection. Compiled Gray shader/grayscale/URP pipeline NOT decoded or equivalent; original color textures are retained without recolor. Native visible acceptance pending.'}
 if profile.get('schema')!=1 or profile.get('entries')!=[expected]or source_id!=123 or scope_ids is not None or prefab!=expected['sourcePrefab']or not factory_pose or factory_pose.get('sourceKind')!=123 or factory_pose.get('effectiveQuaternion')!={'x':0.,'y':0.,'z':0.,'w':1.}:raise ValueError('source41 Gray123 owner/profile/factory differs')
 if hashlib.sha256((assets/prefab).read_bytes()).hexdigest()!=expected['sourcePrefabSha256']or mat.relative_to(assets).as_posix()!=expected['material']or hashlib.sha256(mat.read_bytes()).hexdigest()!=expected['materialSha256']or shader!=expected['shaderGuid']or shaderpath.relative_to(assets).as_posix()!=expected['shader']or hashlib.sha256(shaderpath.read_bytes()).hexdigest()!=expected['shaderSha256']:raise ValueError('source41 Gray123 exact material/shader/prefab SHA differs')
 matches=[r for r in expected['grayRenderers']if r['particleSha256']==hashlib.sha256(particle.encode()).hexdigest()and r['rendererSha256']==hashlib.sha256(renderer.encode()).hexdigest()]
 if len(matches)!=1:raise ValueError('source41 Gray123 exact PS/renderer differs')
 saved=block(mt,'m_SavedProperties');floats=block(saved,'m_Floats');colors=block(saved,'m_Colors');texture=block(block(saved,'m_TexEnvs'),'_MainTex')
 if float(e.required(floats,'_Brightness'))!=1 or float(e.required(floats,'_Transparent'))!=1 or colors.strip()not in ('','{}')or e.vector(texture,'m_Scale')!={'x':1.,'y':1.}or e.vector(texture,'m_Offset')!={'x':0.,'y':0.}:raise ValueError('source41 Gray123 identity material uniforms differ')
 if expected['mainTextureGuid']not in e.required(texture,'m_Texture')or hashlib.sha256((assets/expected['mainTexture']).read_bytes()).hexdigest()!=expected['mainTextureSha256']:raise ValueError('source41 Gray123 exact MainTex differs')
 return {'profileSha256':hashlib.sha256(raw).hexdigest(),'sourceShaderGuid':shader,'sourceShaderSha256':expected['shaderSha256'],'oldShaderGuid':expected['oldShaderGuid'],'oldShaderSha256':expected['oldShaderSha256'],'sourceShaderBytesIdentical':True,'compiledGrayDecoded':False,'compiledGrayEquivalent':False,'mainTexture':expected['mainTexture'],'mainTextureSha256':expected['mainTextureSha256'],'mainTextureAlreadyGray':False,'textureRecolored':False,'sourceParticleFileId':matches[0]['particleFileId'],'sourceRendererFileId':matches[0]['rendererFileId'],'policy':expected['policy']}


def source41_ordinary7_factory_pose(config_path, assets, prefab, source_id):
 path=pathlib.Path(config_path);raw=path.read_bytes();config=json.loads(raw)
 expected={0: ('PeaSplat', 'Resources/Particle/Prefabs/PeaSplat.prefab', '99114dc7c23782d448fa9821116b41a0d46ca7a0d8c95b0337ba1b5df035041d'), 18: ('IronPeaSplat', 'Resources/Particle/Prefabs/IronPeaSplat.prefab', '4c9474620ea07bc56be4bdecf043fe4605a57b9c6da9aa8130caab6128e8294e'), 44: ('StarSplat', 'Resources/Particle/Prefabs/StarSplat.prefab', 'b472c27263afe2bacc7346424e0b60f91b60bb4c1f1a198d731c7b5334b09970'), 46: ('MagnetStarSplat', 'Resources/Particle/Prefabs/MagnetStarSplat.prefab', 'd55b8991a464ebccb5255f35fad9c675df72f509f24f0b4a8774c98c5c8334bb'), 111: ('SmallMelonSplat', 'Resources/Particle/Prefabs/SmallMelonSplat.prefab', '60755a933213747ea07d919b63e8b2de12772e6829527f39ce01117186a5e397'), 123: ('MelonSplat_magnet', 'Resources/Particle/Prefabs/MelonSplat_magnet.prefab', 'd86598f155d4bf4b26edb4b3643dd19fa05c52d0f000bd77df2ea6a36c73cad2'), 124: ('MelonSplat_iron', 'Resources/Particle/Prefabs/MelonSplat_iron.prefab', '7bde0df22c13f10f06a97459f90e18ceea2eb3802c42993c5a39a3e2b50c223f')}
 callers={0: [(6453990720, 'direct'), (6453990992, 'direct')], 18: [(6453995984, 'pooled'), (6453996288, 'pooled'), (6453981632, 'direct'), (6453981904, 'direct')], 44: [(6453979568, 'direct'), (6453979840, 'direct')], 46: [(6453996704, 'pooled'), (6453997008, 'pooled')], 111: [(6446778544, 'pooled'), (6446778768, 'pooled')], 123: [(6446775568, 'pooled'), (6446775888, 'pooled')], 124: [(6446774480, 'pooled'), (6446774800, 'pooled')]}
 if config.get('schema')!=1 or config.get('sourceVersion')!='4.1' or config.get('profile')!='source41-ordinary7-identity-factories' or source_id not in expected or config.get('sourceBinarySha256')!='5b2399a1b38668cdb43a7bc0377932a1a8c19c286b9809e350a1aaa83f95d671':raise ValueError('source41 ordinary7 factory scope differs')
 rows=[r for r in config['records']if r['kind']==source_id]
 if len(rows)!=1:raise ValueError('source41 ordinary7 duplicate/missing owner')
 row=rows[0];name,source,sourcehash=expected[source_id]
 if (row['enumName'],row['sourcePrefab'],row['sourcePrefabSha256'])!=(name,source,sourcehash) or prefab!=source or hashlib.sha256((assets/prefab).read_bytes()).hexdigest()!=sourcehash:raise ValueError('source41 ordinary7 source identity differs')
 def pinned(key):
  proof=config['inputs'][key];p=pathlib.Path(proof['path']);p=p if p.is_absolute()else path.parent/p;b=p.read_bytes()
  if hashlib.sha256(b).hexdigest()!=proof['sha256']:raise ValueError('source41 ordinary7 evidence SHA differs')
  return b.decode('utf-8-sig')if key=='enumScript'else json.loads(b)
 if not re.search(r'^\s*'+re.escape(name)+r'\s*=\s*'+str(source_id)+r',?\s*$',pinned('enumScript'),re.M):raise ValueError('source41 ordinary7 enum differs')
 metadata=pinned('methodMap');codes={};checked=[]
 allcallers={va for pairs in callers.values()for va,_ in pairs};required={0x1804ca480,0x1804c9ff0,0x180753380,0x180c68650,0x18044ea20,0x18071b1c0}|allcallers
 if len(config['methods'])!=len(required)or{int(m['address'],16)for m in config['methods']}!=required:raise ValueError('source41 ordinary7 body closure differs')
 for method in config['methods']:
  va=int(method['address'],16);b=next((b for a,b in pinned(method['primary'])['functions'].items()if int(a,16)==va),None)
  if not b or int(b['entry_point'],16)!=va or hashlib.sha256(b['decompiled_code'].encode()).hexdigest()!=method['codeSha256'] or not any(m['Address']+0x180000000==va and m['Name']==method['method']for m in metadata['ScriptMethod']):raise ValueError('source41 ordinary7 exact method/RVA/body differs')
  codes[va]=b['decompiled_code'];checked.append({k:v for k,v in method.items()if k!='primary'})
 if not any(m['Address']+0x180000000==0x18351d278 and m['Value']=='Particle/Prefabs/'for m in metadata['ScriptString'])or not any(m['Address']+0x180000000==0x183500fb8 and m['Name']=='Method$Core.Lawnf.GetDict<ParticleType, GameObject>()'for m in metadata['ScriptMetadataMethod']):raise ValueError('source41 ordinary7 loader prefix/generic differs')
 if not any(m['Address']+0x180000000==0x1834d3740 and m['Name']=='UnityEngine.Quaternion_TypeInfo'for m in metadata['ScriptMetadata']):raise ValueError('source41 ordinary7 quaternion identity differs')
 if not all(s in codes[0x180753380]for s in ('FUN_180c68650(DAT_18351d278,1,DAT_183500fb8)','(param_1 + 0x50) = uVar6'))or not all(s in codes[0x1804c9ff0]for s in ('+ 0x100)','(lVar4 + 0x50)','FUN_180c9b470')):raise ValueError('source41 ordinary7 pooled loader route differs')
 if not all(s in codes[0x180c68650]for s in ('FUN_181b99180','FUN_181b98af0','FUN_1819aeaa0','FUN_180cc7ec0','FUN_181474000')):raise ValueError('source41 ordinary7 enum/name/resource dictionary differs')
 for key,pointer,offset in ((0,0x18351f2b8,0x20),(18,0x1834dade0,0xb0),(44,0x1834f0190,0x180)):
  if not any(m['Address']+0x180000000==pointer and m['Value']==expected[key][0]for m in metadata['ScriptString']):raise ValueError('source41 ordinary7 direct loader literal differs')
  loader=codes[0x18071b1c0];literal='DAT_'+hex(pointer)[2:]
  if not all(s in loader for s in ('FUN_1819aeaa0(uVar3,'+literal+',0)','FUN_180cc7ec0(uVar2,DAT_1834d1870)','(lVar1 + '+hex(offset)+') = uVar2')):raise ValueError('source41 ordinary7 direct loader array binding differs')
 direct=codes[0x18044ea20];manager=codes[0x1804ca480]
 if not all(s in direct for s in ('DAT_1834d3740','FUN_180c9b370(uVar5,&local_38,&local_28,uVar4','local_28 = uVar2','uStack_20 = uVar3'))or not all(s in manager for s in ('DAT_1834d3740','FUN_1827e5ee0(lVar7,&local_58,&local_48,0)','FUN_1827e7220(lVar7,&local_58,0)','if (param_6 == 0.0)','100 < iVar5')):raise ValueError('source41 ordinary7 exact identity factory differs')
 if row['callers']!=[{'address':hex(va),'route':route}for va,route in callers[source_id]]:raise ValueError('source41 ordinary7 caller route differs')
 for va,route in callers[source_id]:
  code=codes[va];literal=hex(source_id)if source_id>=10 else str(source_id)
  call=(r'FUN_1804ca480\([^;]*?,'+literal+r',[^;]*?,1,0,0\)')if route=='pooled'else(r'FUN_18044ea20\('+literal+r',[^;]*?,1,0\)')
  if not re.search(call,code,re.S)or any(s in code for s in ('FUN_1827e7420','FUN_1827c2ff0')):raise ValueError('source41 ordinary7 exact caller effect/tail/rotation differs')
 q={'x':0.,'y':0.,'z':0.,'w':1.}
 return q,{'sourceVersion':'4.1','sourceKind':source_id,'method':'exact source CreateParticle/ParticleManager terminal identity pose','effectiveQuaternion':q,'sourceBinarySha256':config['sourceBinarySha256'],'profileSha256':hashlib.sha256(raw).hexdigest(),'primaryBodies':checked,'dormantOnly':source_id==0,'runtimeBoundary':'authored source modules retained; native10ms particle projection, Unity pool/birth order and compiled shader equivalence NOT verified'}


def source41_lobber11_factory_pose(config_path, assets, prefab, source_id):
 return source41_sealed_factory_pose(config_path,assets,prefab,source_id,"particle-lobber11-4.1.json","e4b077735806ffbece0f33991f473831ef5cdeb5644a8da5a6dd46187e2922cf")


def source41_sealed_factory_pose(config_path, assets, prefab, source_id, reference_name, reference_sha, terminal_y90=False):
 path=pathlib.Path(config_path);raw=path.read_bytes();config=json.loads(raw)
 refpath=pathlib.Path(__file__).parent/'reference'/reference_name
 if hashlib.sha256(refpath.read_bytes()).hexdigest()!=reference_sha:raise ValueError('source41 Lobber11 sealed reference differs')
 ref=json.loads(refpath.read_bytes())
 if any(config.get(k)!=ref[k]for k in ('schema','sourceVersion','profile','sourceBinarySha256','records')):raise ValueError('source41 Lobber11 finite profile differs')
 rows=[r for r in ref['records']if r['kind']==source_id]
 if len(rows)!=1:raise ValueError('source41 Lobber11 unsupported effect')
 row=rows[0]
 if prefab!=row['sourcePrefab']or hashlib.sha256((assets/prefab).read_bytes()).hexdigest()!=row['sourcePrefabSha256']or not re.search(r'^guid: '+row['sourcePrefabGuid']+'$',pathlib.Path(str(assets/prefab)+'.meta').read_text(),re.M):raise ValueError('source41 Lobber11 prefab identity differs')
 cache={}
 def pinned(key):
  if key not in cache:
   proof=config['inputs'][key];p=pathlib.Path(proof['path']);p=p if p.is_absolute()else path.parent/p;b=p.read_bytes()
   if hashlib.sha256(b).hexdigest()!=proof['sha256']:raise ValueError('source41 Lobber11 evidence SHA differs')
   if key in ('enumScript','methodMap')and proof['sha256']!=ref[key+'Sha256']:raise ValueError('source41 Lobber11 metadata identity differs')
   cache[key]=b.decode('utf-8-sig')if key=='enumScript'else json.loads(b)
  return cache[key]
 if not re.search(r'^\s*'+re.escape(row['enumName'])+r'\s*=\s*'+str(source_id)+r',?\s*$',pinned('enumScript'),re.M):raise ValueError('source41 Lobber11 exact enum differs')
 if [{k:v for k,v in m.items()if k!='primary'}for m in config['methods']]!=ref['methods']:raise ValueError('source41 Lobber11 exact method closure differs')
 metadata=pinned('methodMap');codes={}
 for m in config['methods']:
  va=int(m['address'],16);b=next((b for a,b in pinned(m['primary'])['functions'].items()if int(a,16)==va),None)
  if not b or int(b['entry_point'],16)!=va or hashlib.sha256(b['decompiled_code'].encode()).hexdigest()!=m['codeSha256']or not any(x['Address']+0x180000000==va and x['Name']==m['method']for x in metadata['ScriptMethod']):raise ValueError('source41 Lobber11 pinned primary body/RVA differs')
  codes[va]=b['decompiled_code']
 if not any(x['Address']+0x180000000==0x18351d278 and x['Value']=='Particle/Prefabs/'for x in metadata['ScriptString'])or not any(x['Address']+0x180000000==0x183500fb8 and x['Name']=='Method$Core.Lawnf.GetDict<ParticleType, GameObject>()'for x in metadata['ScriptMetadataMethod'])or not any(x['Address']+0x180000000==0x1834d3740 and x['Name']=='UnityEngine.Quaternion_TypeInfo'for x in metadata['ScriptMetadata']):raise ValueError('source41 Lobber11 typed loader/identity metadata differs')
 if not all(x in codes[0x180753380]for x in ('FUN_180c68650(DAT_18351d278,1,DAT_183500fb8)','(param_1 + 0x50) = uVar6'))or not all(x in codes[0x1804c9ff0]for x in ('+ 0x100)','(lVar4 + 0x50)','FUN_180c9b470'))or not all(x in codes[0x180c68650]for x in ('FUN_181b99180','FUN_181b98af0','FUN_1819aeaa0','FUN_180cc7ec0','FUN_181474000')):raise ValueError('source41 Lobber11 exact enum-name dictionary route differs')
 direct=codes[0x18044ea20];manager=codes[0x1804ca480]
 if not all(x in direct for x in ('DAT_1834d3740','FUN_180c9b370(uVar5,&local_38,&local_28,uVar4','local_28 = uVar2','uStack_20 = uVar3'))or not all(x in manager for x in ('DAT_1834d3740','FUN_1827e5ee0(lVar7,&local_58,&local_48,0)','FUN_1827e7220(lVar7,&local_58,0)','if (param_6 == 0.0)','100 < iVar5')):raise ValueError('source41 Lobber11 exact identity/reset factory differs')
 for caller in row['callers']:
  code=codes[int(caller['address'],16)];literal=hex(source_id)
  tail=r'(?:0|\(ulonglong\)puVar3 & 0xffffffff00000000)'if source_id==84 else'0'
  call=(r'FUN_1804ca480\([^;]*?,'+literal+r',[^;]*?,1,\s*'+tail+r',0\)')if caller['route']=='pooled'else(r'FUN_18044ea20\('+literal+r',[^;]*?,1,0\)')
  if terminal_y90:
   sequence=('FUN_18044ea20','FUN_1827d4060','FUN_1827c2ff0','FUN_1827e7420')
   if caller['route']!='direct' or not re.search(call,code,re.S) or not all(x in code for x in (*sequence,'local_38 = 0x3fc90fdb00000000','uStack_30 = 0')) or [code.index(x)for x in sequence]!=sorted(code.index(x)for x in sequence):raise ValueError('source41 Fume exact post-create Y90 sequence differs')
   systems=[text for kind,_,text in e.documents((assets/prefab).read_text(encoding='utf-8'))if kind==198]
   if not systems or any(e.required(ps,'prewarm')!='0' or e.required(block(ps,'EmissionModule'),'m_BurstCount')!='0'for ps in systems):raise ValueError('source41 Fume post-create rotation requires no burst/prewarm')
  elif caller['route']=='direct-instantiate':
   # Finite Iron death54: source reason2, actual array slot54, identity quaternion,
   # shadowY+.6, Board.transform parent. No generic Instantiate pose permission.
   if ref['profile']!='source41-npc-death-identity-factories' or source_id!=54 or caller['address']!='0x1806983d0' or not all(x in code for x in ('if (param_2 != 2)','(lVar1 + 0x1d0)','DAT_1834d3740','local_48 = uVar3','uStack_40 = uVar4','(float)uVar5 + 0.6','FUN_180c9b370(uVar2,&local_58,&local_48,uVar7,DAT_183534550)'))or any(x in code for x in ('FUN_1827e7420','FUN_1827c2ff0')):raise ValueError('source41 Iron54 exact death factory pose differs')
  elif not re.search(call,code,re.S)or any(x in code for x in ('FUN_1827e7420','FUN_1827c2ff0')):raise ValueError('source41 Lobber11 actual caller pose differs')
  if caller['route']in ('direct','direct-instantiate'):
   loader=codes[0x18071b1c0];offset=hex(32+8*source_id)
   strings=[x for x in metadata['ScriptString']if x['Value']==row['loaderName'if terminal_y90 else'enumName']]
   if terminal_y90:
    stores=[]
    for x in strings:
     pattern=r'FUN_1819aeaa0\(uVar3,\s*DAT_'+hex(x['Address']+0x180000000)[2:]+r',\s*0\)\s*;(?:(?!FUN_1819aeaa0).)*?\(lVar1 \+ (0x[0-9a-f]+|[0-9]+)\) =\s*uVar2'
     stores.extend(int(n,0)for n in re.findall(pattern,loader,re.S))
    if stores!=[32+8*source_id]:raise ValueError('source41 Fume exact direct-array binding differs')
   elif not any('FUN_1819aeaa0(uVar3,DAT_'+hex(x['Address']+0x180000000)[2:]+',0)'in loader for x in strings)or '(lVar1 + '+offset+') = uVar2'not in loader:raise ValueError('source41 Lobber11 array identity differs')
 q={'x':0.,'y':math.sin(1.5707963705062866*.5),'z':0.,'w':math.cos(1.5707963705062866*.5)}if terminal_y90 else{'x':0.,'y':0.,'z':0.,'w':1.}
 return q,{'sourceVersion':'4.1','sourceKind':source_id,'method':('source CreateParticle identity birth then synchronous final Y90; no burst/prewarm; first continuous emission/native10ms timing NOT Unity-runtime verified'if terminal_y90 else'exact source CreateParticle/ParticleManager terminal identity pose'),'effectiveQuaternion':q,'sourceBinarySha256':ref['sourceBinarySha256'],'profileSha256':hashlib.sha256(json.dumps({**{k:v for k,v in config.items()if k!='inputs'},'inputs':{k:{'sha256':v['sha256']}for k,v in config['inputs'].items()}},sort_keys=True,separators=(',',':')).encode()).hexdigest(),'referenceSha256':reference_sha,'primaryBodies':ref['methods'],'runtimeBoundary':'source modules retained; native10ms projection, Unity pool/birth order and compiled shader parity NOT verified'}


def source41_pooled_cherry14_sorting(assets,prefab,source_id,docs,factory_pose):
 # Exact complete resource; no generic permission for child SortingGroups.
 if source_id!=14 or prefab!='Resources/particle/prefabs/BombCloudSmall.prefab' or hashlib.sha256((assets/prefab).read_bytes()).hexdigest()!='91f31a986a2861d0a2793595c618e838649b4aa5df6bc2bc430751502e87218a' or not factory_pose or factory_pose.get('sourceKind')!=14:raise ValueError('pooled cherry14 sorting source/factory differs')
 if sorted(k for k,_,_ in docs)!=[1,1,1,4,4,4,198,198,198,199,199,199,210]:raise ValueError('pooled cherry14 complete particle hierarchy differs')
 objects={i:t for k,i,t in docs if k==1};trans={i:t for k,i,t in docs if k==4};particles={e.reference(t,'m_GameObject') for k,i,t in docs if k==198};renderers={e.reference(t,'m_GameObject'):t for k,i,t in docs if k==199}
 if particles!=set(objects) or set(renderers)!=particles:raise ValueError('pooled cherry14 particle/renderer coverage differs')
 groups=[(i,t)for k,i,t in docs if k==210];ident,body=groups[0];owner=e.reference(body,'m_GameObject')
 if ident!=210589667821646929 or owner!=1724804207875695 or e.required(body,'m_Enabled')!='1' or e.required(body,'m_SortAtRoot')!='1' or int(e.required(body,'m_SortingLayerID'))!=-1660619275 or int(e.required(body,'m_SortingLayer'))!=98 or int(e.required(body,'m_SortingOrder'))!=1:raise ValueError('pooled cherry14 exact child sorting group differs')
 if e.required(trans[4587765826080250],'m_Children')!='[]':raise ValueError('pooled cherry14 sorting group owns unexpected descendants')
 tag=assets.parent/'ProjectSettings/TagManager.asset';raw=tag.read_bytes()
 if hashlib.sha256(raw).hexdigest()!='543e51c1fc61262918309779ddaa024dffcdb796f5d5176ff57c798797ec5de4':raise ValueError('pooled cherry14 source sorting layer identity differs')
 layers=re.findall(r'- name: (.*?)\n    uniqueID: (\d+)',raw.decode('utf-8-sig').split('m_SortingLayers:')[1].split('m_RenderingLayers:')[0])
 if layers[98]!=('particle11','2634348021') or layers[102]!=('up','327025431'):raise ValueError('pooled cherry14 source sorting layer order differs')
 keys={};renderer_proof=[]
 for tid,t in trans.items():
  oid=e.reference(t,'m_GameObject');r=renderers[oid];order=int(e.required(r,'m_SortingOrder'))
  if e.required(r,'m_Enabled')!='1' or int(e.required(r,'m_SortingLayerID'))!=327025431 or int(e.required(r,'m_SortingLayer'))!=102:raise ValueError('pooled cherry14 source renderer layer differs')
  keys[tid]=(98,1,order)if oid==owner else(102,order,0)
  renderer_proof.append({'sourceTransformFileId':tid,'effectiveSortKey':list(keys[tid]),'serializedRenderer':r,'sha256':hashlib.sha256(r.encode()).hexdigest()})
 return keys,{'sourceFileId':ident,'sourceGameObjectFileId':owner,'serializedSortingGroup':body,'sha256':hashlib.sha256(body.encode()).hexdigest(),'sortingLayerProjectSource':{'path':'ProjectSettings/TagManager.asset','sha256':hashlib.sha256(raw).hexdigest()},'renderers':renderer_proof,'nativeOrderContract':'all three source emitters retained and ordered by effective source sorting layer/order; native Tod AddTail/Draw preserves descriptor order','runtimeBoundary':'one native system render order; interleaving with external Unity renderers and global SortingLayer parity NOT equivalent or runtime verified'}


def source41_factory_pose(config_path, assets, prefab, source_id):
 if json.loads(pathlib.Path(config_path).read_text(encoding='utf-8')).get('profile')=='source41-star6-identity-factories':return source41_sealed_factory_pose(config_path,assets,prefab,source_id,'particle-star6-4.1.json','1375ca9bb536514c84621c3ce7299c1ec8b7658d2c9a7c63eae428271c408763')
 if json.loads(pathlib.Path(config_path).read_text(encoding="utf-8")).get("profile")=="source41-pooled-cherry14-identity-factories":return source41_sealed_factory_pose(config_path,assets,prefab,source_id,"particle-pooled-cherry14-4.1.json","9fc1afdbcb6c107a183e8383213196de426c965c655e7537980da3a8048d4694")
 if json.loads(pathlib.Path(config_path).read_text(encoding="utf-8")).get("profile")=="source41-npc-death-identity-factories":return source41_sealed_factory_pose(config_path,assets,prefab,source_id,"particle-npc-death-4.1.json","21e0834c78d0c5dadf87c6d28c25b558a1be3ddae3b3ea6af84e574e61ab50d6")
 if json.loads(pathlib.Path(config_path).read_text(encoding="utf-8")).get("profile")=="source41-pooled24-identity-factories":return source41_sealed_factory_pose(config_path,assets,prefab,source_id,"particle-pooled24-4.1.json","d80348eeea470e3258f38b583841113003e612ad2e3065acaa45acf7a143ed23")
 if json.loads(pathlib.Path(config_path).read_text(encoding="utf-8")).get("profile")=="source41-fume91-94-direct-array-y90":return source41_sealed_factory_pose(config_path,assets,prefab,source_id,"particle-fume91-94-4.1.json","3abebda49d54ce9f146bb33b31156660557731e9e2abbd5eedea73bafac5cdbd",terminal_y90=True)
 if json.loads(pathlib.Path(config_path).read_text(encoding="utf-8")).get("profile")=="source41-puff17-identity-factories":return source41_sealed_factory_pose(config_path,assets,prefab,source_id,"particle-puff17-4.1.json","dfb27d6ee1ef24715742c0beecc3210379c632f2ed4fc098a09d6addf6a39a77")
 if json.loads(pathlib.Path(config_path).read_text(encoding='utf-8')).get('profile')=='source41-lobber11-identity-factories':return source41_lobber11_factory_pose(config_path,assets,prefab,source_id)
 if json.loads(pathlib.Path(config_path).read_text(encoding='utf-8')).get('profile')=='source41-ordinary7-identity-factories':return source41_ordinary7_factory_pose(config_path,assets,prefab,source_id)
 if json.loads(pathlib.Path(config_path).read_text(encoding='utf-8')).get('profile')=='source41-garlic57-pooled-identity':return source41_garlic57_factory_pose(config_path,assets,prefab,source_id)
 if json.loads(pathlib.Path(config_path).read_text(encoding='utf-8')).get('profile')=='source41-next3-identity-factories':return source41_identity_factory_pose(config_path,assets,prefab,source_id)
 config_path=pathlib.Path(config_path);config=json.loads(config_path.read_text(encoding='utf-8'))
 def pinned(row):
  path=pathlib.Path(row['path']);path=path if path.is_absolute() else config_path.parent/path
  raw=path.read_bytes()
  if hashlib.sha256(raw).hexdigest()!=row['sha256']:raise ValueError('source41 factory evidence hash differs')
  return path,raw
 _,raw=pinned(config['manifest']);manifest=json.loads(raw)
 matches=[r for r in manifest['records']if r['kind']==source_id and r['prefab']==prefab]
 if manifest['sourceVersion']!='4.1' or manifest.get('schemaVersion')!=2 or len(matches)!=1 or source_id not in (19,21,30):raise ValueError('unsupported source41 factory pose owner')
 row=matches[0];angle=1.5707963705062866
 if row['prefabSha256']!=hashlib.sha256((assets/prefab).read_bytes()).hexdigest() or row['finalEulerRadians']!=[0,angle,0] or row['finalRotationAxis']!='Y' or row['rotationFactoryVA']!='0x1827c2ff0' or row['parent']!='Board.transform' or row['arrayOffset']!=32+8*source_id:
  raise ValueError('source41 Fume Y90 factory contract differs')
 if source_id in (21,30) and(row['instantiateEulerRadians']!=[0,angle,0] or row['instantiateRotationAxis']!='Y' or row['factoryVA']!='0x180c9b370' or not row['authoredRootRotationOverwrittenByArgument']):raise ValueError('source41 direct Fume factory contract differs')
 root=pathlib.Path(config['primaryRoot']);root=root if root.is_absolute() else config_path.parent/root
 loader=root/manifest['primaryRaw'];loader_raw=loader.read_bytes()
 if hashlib.sha256(loader_raw).hexdigest()!=manifest['primaryRawSha256']:raise ValueError('source41 particle loader evidence differs')
 _,metadata_raw=pinned(config['methodMap']);metadata=json.loads(metadata_raw);base=0x180000000
 for va,name in [('0x180c9b370','UnityEngine.Object$$Instantiate<object>'),(row['rotationFactoryVA'],'UnityEngine.Quaternion$$Internal_FromEulerRad')]:
  if not any(m['Address']+base==int(va,16)and m['Name']==name for m in metadata['ScriptMethod']):raise ValueError('source41 factory method RVA differs')
 for pointer,value in [(manifest['prefixPointerVA'],manifest['prefix']),(row['namePointerVA'],row['enumName'])]:
  if not any(m['Address']+base==int(pointer,16)and m['Value']==value for m in metadata['ScriptString']):raise ValueError('source41 particle loader string differs')
 checked=[]
 for caller in row['callers']:
  proof=next(c for c in manifest['callerBodies']if c['method']==caller);primary=json.loads((root/proof['primaryRaw']).read_text(encoding='utf-8'));functions=primary.get('functions',primary)
  body=next((v for a,v in functions.items()if int(a,16)==int(proof['entryPoint'],16)),None)
  qualified='$$'.join(caller.rsplit('.',1))
  if not body or hashlib.sha256(body['decompiled_code'].encode()).hexdigest()!=proof['decompiledCodeSha256'] or not all(s in body['decompiled_code']for s in ('FUN_1827c2ff0','0x3fc90fdb00000000')) or not any(m['Name']==qualified and m['Address']+base==int(proof['entryPoint'],16)for m in metadata['ScriptMethod']):raise ValueError('source41 Fume caller body differs')
  code=body['decompiled_code'];operations=[p['operation']for p in proof['poseSequence']]
  if proof['finalEulerRadians']!=[0,angle,0] or any(p['entryPoint']!='0x1827c2ff0' or p['eulerRadians']!=[0,angle,0]for p in proof['poseSequence']if p['operation']=='Quaternion.Internal_FromEulerRad'):raise ValueError('source41 caller quaternion argument differs')
  if caller=='FumeShroom.Shoot1':
   if source_id!=19 or proof['directInstantiateInCaller'] or operations!=['CreateParticle.SetParticle','GameObject.get_transform','Quaternion.Internal_FromEulerRad','Transform.set_rotation'] or 'FUN_180c9b370'in code or not all(s in code for s in ('FUN_18044ea20(0x13,','FUN_1827d4060','FUN_1827e7420')) or not(code.index('FUN_18044ea20')<code.index('FUN_1827c2ff0')<code.index('FUN_1827e7420')):raise ValueError('source41 ordinary19 post-create pose sequence differs')
   sequence=proof['poseSequence']
   if [p['entryPoint']for p in sequence]!=['0x18044ea20','0x1827d4060','0x1827c2ff0','0x1827e7420'] or sequence[0]['particleKind']!=19 or sequence[0]['birthRotation']!='Quaternion.identity' or not sequence[0]['setLayer']:raise ValueError('source41 ordinary19 pose call arguments differ')
   factory=manifest['setParticleFactory'];factory_raw=(root/factory['primaryRaw']).read_bytes()
   if hashlib.sha256(factory_raw).hexdigest()!=factory['primaryRawSha256']:raise ValueError('source41 ordinary19 factory evidence differs')
   functions=json.loads(factory_raw)['functions'];f=next((v for a,v in functions.items()if int(a,16)==int(factory['entryPoint'],16)),None)
   if factory['entryPoint']!='0x18044ea20' or factory['birthRotation']!='Quaternion.identity' or factory['parent']!='Board.transform' or factory['setLayerWhenRequestedVA']!='0x18044e700' or not f or hashlib.sha256(f['decompiled_code'].encode()).hexdigest()!=factory['decompiledCodeSha256'] or 'FUN_180c9b370'not in f['decompiled_code']:raise ValueError('source41 ordinary19 factory contract differs')
   ps=[b for k,_,b in e.documents((assets/prefab).read_text(encoding='utf-8'))if k==198]
   if len(ps)!=1 or e.required(ps[0],'prewarm')!='0' or e.required(block(ps[0],'EmissionModule'),'m_BurstCount')!='0' or manifest['cosmeticBoundary']['prewarm'] or manifest['cosmeticBoundary']['burstCount']!=0:raise ValueError('source41 ordinary19 prewarm/burst needs birth-order adapter')
  elif not proof['directInstantiateInCaller'] or operations!=['Quaternion.Internal_FromEulerRad','Object.Instantiate'] or proof['poseSequence'][1]!={'operation':'Object.Instantiate','entryPoint':'0x180c9b370','birthRotation':'Y90','parent':'Board.transform'} or 'FUN_180c9b370'not in code or code.index('FUN_1827c2ff0')>code.index('FUN_180c9b370'):raise ValueError('source41 direct Fume pose sequence differs')
  checked.append({'method':caller,'address':proof['entryPoint'],'codeSha256':proof['decompiledCodeSha256'],'poseSequence':proof['poseSequence']})
 q={'x':0.,'y':math.sin(angle*.5),'z':0.,'w':math.cos(angle*.5)}
 return q,{'sourceVersion':'4.1','method':'source caller-specific terminal Y90 pose at Shoot/Board.transform','directInstantiateAddress':'0x180c9b370','rotationFactoryAddress':row['rotationFactoryVA'],'sourceEulerRadians':[0,angle,0],'sourceAxis':'Y','effectiveQuaternion':q,'sourceBinarySha256':manifest['sourceBinarySha256'],'manifestSha256':hashlib.sha256(raw).hexdigest(),'loaderEvidenceSha256':manifest['primaryRawSha256'],'callers':checked,'simulationProperty':{'yaml':'moveWithTransform','raw':0,'enumMapping':'not independently decoded; do not reinterpret as the C# enum'},'birthOrderLimit':'ordinary19 creates then rotates synchronously; no prewarm/no burst. First continuous-emission timing versus post-create rotation and native10ms scheduling NOT Unity-runtime verified; final-Y90 compatibility projection requires native visual acceptance','numericPolicy':'source float Euler retained; standard quaternion evaluation, native float projection; no bit-exact Unity quaternion rounding claim'}


def source41_material_profile(profile_path,assets,prefab,source_id,scope_ids,mat,mt,shader,shaderpath,factory_pose):
 if profile_path is None:raise ValueError('source41 material requires exact scoped profile')
 raw=pathlib.Path(profile_path).read_bytes();profile=json.loads(raw)
 matches=[r for r in profile['entries']if r['sourceKind']==source_id and r['sourcePrefab']==prefab and r['sourceComponentIds']==scope_ids]
 if profile.get('schema')!=1 or len(matches)!=1:raise ValueError('source41 material resource/prefab/PS profile differs')
 row=matches[0];shaderhash=hashlib.sha256(shaderpath.read_bytes()).hexdigest();materialhash=hashlib.sha256(mat.read_bytes()).hexdigest()
 if row['sourcePrefabSha256']!=hashlib.sha256((assets/prefab).read_bytes()).hexdigest() or row['shaderGuid']!=shader or row['shaderSha256']!=shaderhash or row['materialSource']!=mat.relative_to(assets).as_posix() or row['materialSha256']!=materialhash or row['normalizedMaterialSha256']!=hashlib.sha256(mt.replace(shader,row['oldShaderGuid']).encode()).hexdigest():raise ValueError('source41 material/shader hash differs')
 if row.get('ownerDomain')=='nativeSource41Projectile139':
  if source_id!=3139 or prefab!='Resources/bullet/prefabs/Bullet_lotusSpruce.prefab' or scope_ids!=[198099118695303065] or row['sourcePrefabSha256']!='b35991f53cf0319e8cb6c6c0d77e80ba35908ddeec31b4441ddb69155452b8ee' or row.get('cacheResourceKind')!=3139:raise ValueError('source139 exact material owner differs')
 elif row.get('ownerDomain')=='nativeSource41Stars':
  if source_id!=41 or prefab!='Resources/particle/prefabs/BombKirov.prefab' or scope_ids is not None or row['sourcePrefabSha256']!='2267c0ff086829a1f71ce05320e9c2aa11040f5081a7977c8961f6a1648d2557' or row.get('cacheResourceKind')!=9041 or not factory_pose or factory_pose.get('sourceKind')!=41:raise ValueError('source41 Star41 exact material/factory owner differs')
 elif row.get('ownerDomain')=='nativeSource41Zombies':
  npc_scopes={(38, 'Resources/zombies/_prefab/IronGargantuar.prefab', (198533803739292891,)): ('cf81f1ba80d98e6ff3431ff38a7bd737249a28b16c48fb01add5ec078a762b94', 8120), (39, 'Resources/zombies/_prefab/IronRedGargantuar.prefab', (198533803739292891,)): ('2c2d8bc4ed04a6034a696a6e112d43b0cfb1b011d6477d5b4b585c11b919d757', 8121), (21, 'Resources/zombies/_prefab/DollDiamond.prefab', (198571718729274231,)): ('67d24ffb3949061d48ecaa6563c291d82044824599c508e39639f698b4835691', 8114), (22, 'Resources/zombies/_prefab/DollGold.prefab', (198571718729274231,)): ('6c3e641f888613bfb3fc6709a0e68c3adcc967f5d19ee151c2880c0f6e56bbe9', 8116), (23, 'Resources/zombies/_prefab/DollSilver.prefab', (198571718729274231,)): ('32c5f533e16d10a4504f7433facdf6d7a9e95625d13e065909eb8e2c56812ed5', 8118), (48, 'Resources/zombies/_prefab/NewYearZombie.prefab', (198215879266689626,)): ('d380867dbfd6f02ae52d7dcfb3465a1ee127cd66044c0ff3ae17cc65b993b97a', 8122), (48, 'Resources/zombies/_prefab/NewYearZombie.prefab', (198743393880019028,)): ('d380867dbfd6f02ae52d7dcfb3465a1ee127cd66044c0ff3ae17cc65b993b97a', 8123), (48, 'Resources/zombies/_prefab/NewYearZombie.prefab', (198572839542275309,)): ('d380867dbfd6f02ae52d7dcfb3465a1ee127cd66044c0ff3ae17cc65b993b97a', 8124), (103, 'Resources/zombies/_prefab/WallNutZombie.prefab', (198000955326284023,)): ('153c5bdb96f4ef2722b0c7711af772611c67b3c536cab054609a72b7df02bf07', 8147), (106, 'Resources/zombies/_prefab/BucketNutZombie.prefab', (198632746491512912,)): ('a2a212973b9a6b6c498ec81ecf1061e60b66d310ce578fca643fed6a0e6e38ff', 8148), (107, 'Resources/zombies/_prefab/CherryNutZombie.prefab', (198689364072382846,)): ('af63daed5f790e1dc006fb605dd33a7d4992657eb5d3495faff4791cd8d0c2bc', 8149)}
  expected=npc_scopes.get((source_id,prefab,tuple(scope_ids or [])))
  if expected is None or row['sourcePrefabSha256']!=expected[0] or row.get('cacheResourceKind')!=expected[1]:raise ValueError('source41 NPC exact kind/prefab/PS/cache differs')
 elif row.get('ownerDomain')=='nativeSource41Plants':
  actor_scopes={(3, 'Resources/Plants/WallNut/WallNutprefab.prefab', (198336590748365959,)): ('f4109ef9d6583a4af14c85d6280392ac4f9eeca4a1fcc5f531eff44a5e51caf9', 7600), (3, 'Resources/Plants/WallNut/WallNutprefab.prefab', (198313026266067498,)): ('f4109ef9d6583a4af14c85d6280392ac4f9eeca4a1fcc5f531eff44a5e51caf9', 7601), (24, 'Resources/Plants/Pumpkin/Pumpkinprefab.prefab', (198161607090078389,)): ('79b3dba73d2f3cbc71c25375f3202b614e32f3d26d993d3c72503db60261f9c7', 7602), (24, 'Resources/Plants/Pumpkin/Pumpkinprefab.prefab', (198632457200066912,)): ('79b3dba73d2f3cbc71c25375f3202b614e32f3d26d993d3c72503db60261f9c7', 7603), (1027, 'Resources/Plants/TallNut/TallNutprefab.prefab', (198336590748365959,)): ('d92541837cd5da06dbec69179d5da9ca49ed37a8ee9f54ad46043e570a4e6485', 7604), (1027, 'Resources/Plants/TallNut/TallNutprefab.prefab', (198313026266067498,)): ('d92541837cd5da06dbec69179d5da9ca49ed37a8ee9f54ad46043e570a4e6485', 7605), (1029, 'Resources/Plants/WallNut/IronNutprefab.prefab', (198336590748365959,)): ('cb0c867b5b0a9e6368b3331eeaaf9c4aa2b83b049fead2b4f7ab5b6a27f28ace', 7606), (1029, 'Resources/Plants/WallNut/IronNutprefab.prefab', (198313026266067498,)): ('cb0c867b5b0a9e6368b3331eeaaf9c4aa2b83b049fead2b4f7ab5b6a27f28ace', 7607), (1073, 'Resources/Plants/TallNut/TallFireNutprefab.prefab', (198632457200066912,)): ('e942953be0fa53e78ed8cb4b6312a340a2b54b81044caff5d5370f12a3670bc7', 7608), (1073, 'Resources/Plants/TallNut/TallFireNutprefab.prefab', (198918264173551851,)): ('e942953be0fa53e78ed8cb4b6312a340a2b54b81044caff5d5370f12a3670bc7', 7609), (1088, 'Resources/Plants/Pumpkin/CactusPumpkin/CactusPumpkinprefab.prefab', (198002669891404536,)): ('1c9b3295624e5ba5435798e617ef04946e039355a2502b0e351853f3c80aed00', 7610), (1088, 'Resources/Plants/Pumpkin/CactusPumpkin/CactusPumpkinprefab.prefab', (198634108722742392,)): ('1c9b3295624e5ba5435798e617ef04946e039355a2502b0e351853f3c80aed00', 7611), (1089, 'Resources/Plants/Pumpkin/StarPumpkin/StarPumpkinprefab.prefab', (198002669891404536,)): ('7570d012e9298873aece539b8b68143199a452951f1f118528c5fc6013f6976c', 7612), (1089, 'Resources/Plants/Pumpkin/StarPumpkin/StarPumpkinprefab.prefab', (198634108722742392,)): ('7570d012e9298873aece539b8b68143199a452951f1f118528c5fc6013f6976c', 7613), (1189, 'Resources/Plants/WallNut/IceNut/IceNutprefab.prefab', (198336590748365959,)): ('bd6faddfe0ffa6a287dcf5645fa8dd84581709b19410ea3bcbe1b0c32c0d248f', 7614), (1189, 'Resources/Plants/WallNut/IceNut/IceNutprefab.prefab', (198313026266067498,)): ('bd6faddfe0ffa6a287dcf5645fa8dd84581709b19410ea3bcbe1b0c32c0d248f', 7615), (1200, 'Resources/Plants/Pumpkin/ScaredyPumpkin/ScaredyPumpkinprefab.prefab', (198313026266067498,)): ('fea3a4813a3cb443fce3912c0a7e06bf086c8840b0b51b00105ce9461f81db8d', 7616), (1200, 'Resources/Plants/Pumpkin/ScaredyPumpkin/ScaredyPumpkinprefab.prefab', (198642988549198181,)): ('fea3a4813a3cb443fce3912c0a7e06bf086c8840b0b51b00105ce9461f81db8d', 7617), (1235, 'Resources/Plants/WallNut/FireNut/FireNutprefab.prefab', (198634108722742392,)): ('76b27b4d3f05f64934110c6328edba9a82fb3e85ad4d90c392048e947d7ff99f', 7618), (1235, 'Resources/Plants/WallNut/FireNut/FireNutprefab.prefab', (198371939378208658,)): ('76b27b4d3f05f64934110c6328edba9a82fb3e85ad4d90c392048e947d7ff99f', 7619), (1278, 'Resources/Plants/WallNut/GarlicNut/GarlicNutprefab.prefab', (198969106005120503,)): ('2581f6599cb2a663631a3d1f88b903dcd96a8bbd75e29d8fb95500a13b418301', 7620), (1278, 'Resources/Plants/WallNut/GarlicNut/GarlicNutprefab.prefab', (198875609422105747,)): ('2581f6599cb2a663631a3d1f88b903dcd96a8bbd75e29d8fb95500a13b418301', 7621), (1283, 'Resources/Plants/TorchWood/NutTorch/TorchFireNutprefab.prefab', (198336590748365959,)): ('58a428f8d1815a3b2ca2caad134f1177884a7ed35a4314cded5f098bcc942721', 7622), (1283, 'Resources/Plants/TorchWood/NutTorch/TorchFireNutprefab.prefab', (198313026266067498,)): ('58a428f8d1815a3b2ca2caad134f1177884a7ed35a4314cded5f098bcc942721', 7623), (1289, 'Resources/Plants/Pumpkin/TorchPumpkin/TorchFirePumpkinprefab.prefab', (198161607090078389,)): ('49687c8f33eaa836346f61fa3607f7cefa2df1284d54e3b678a1165e313cc280', 7624), (1289, 'Resources/Plants/Pumpkin/TorchPumpkin/TorchFirePumpkinprefab.prefab', (198632457200066912,)): ('49687c8f33eaa836346f61fa3607f7cefa2df1284d54e3b678a1165e313cc280', 7625), (1323, 'Resources/Plants/Pumpkin/GarlicPumpkin/GarlicPumpkinprefab.prefab', (198161607090078389,)): ('9e25d7dfc13bbcf946d418238c060f907425771f18c6a3007c6f34df64c0b33a', 7626), (1323, 'Resources/Plants/Pumpkin/GarlicPumpkin/GarlicPumpkinprefab.prefab', (198632457200066912,)): ('9e25d7dfc13bbcf946d418238c060f907425771f18c6a3007c6f34df64c0b33a', 7627), (1334, 'Resources/Plants/Pumpkin/SeaPumpkin/SeaPumpkinprefab.prefab', (198313026266067498,)): ('d307809b3eeac38a11f9840b77e0011c84db216b29235b700e30418d67b16cd1', 7628), (1334, 'Resources/Plants/Pumpkin/SeaPumpkin/SeaPumpkinprefab.prefab', (198969106005120503,)): ('d307809b3eeac38a11f9840b77e0011c84db216b29235b700e30418d67b16cd1', 7629), (1352, 'Resources/Plants/Pumpkin/MelonPumpkin/MelonPumpkinprefab.prefab', (198470112387431263,)): ('f9f3dea28b94edd6be9e81bee922c34c08b108ec2be1d8a74122693d4275c092', 7630), (1352, 'Resources/Plants/Pumpkin/MelonPumpkin/MelonPumpkinprefab.prefab', (198302127217294661,)): ('f9f3dea28b94edd6be9e81bee922c34c08b108ec2be1d8a74122693d4275c092', 7631), (1444, 'Resources/Plants/Pumpkin/EnderPumpkin/EnderPumpkinprefab.prefab', (198161607090078389,)): ('5e887e70a06e14b6aca2d2cf13a7ba29a70a758ca4242393304a62612e076586', 7632), (1444, 'Resources/Plants/Pumpkin/EnderPumpkin/EnderPumpkinprefab.prefab', (198632457200066912,)): ('5e887e70a06e14b6aca2d2cf13a7ba29a70a758ca4242393304a62612e076586', 7633)}
  actor_scopes.update({(1048, 'Resources/Plants/WallNut/CaltropNut/CaltropNutprefab.prefab', (198161607090078389,)): ('ed1b6886e228a240ae1579e4e644d1d7f0d40f61b72c4fd26e4df356a934c6b5', 7634), (1048, 'Resources/Plants/WallNut/CaltropNut/CaltropNutprefab.prefab', (198302127217294661,)): ('ed1b6886e228a240ae1579e4e644d1d7f0d40f61b72c4fd26e4df356a934c6b5', 7635)})
  actor_scopes.update({(35, 'Resources/Plants/PineFurnace/PineFurnaceprefab.prefab', (198977153420339851,)): ('89607f5a96d8c998c04dbf93cb3af39e47ea3cc2879c7ddca26706593d4c0048', 7636), (1223, 'Resources/Plants/PineFurnace/SpruceFurnace/SpruceFurnaceprefab.prefab', (198632457200066912,)): ('a900a5d3cdde724dd2e222f54f9690587df75757c604a9cf3b215b0d726bf2d4', 7637), (1224, 'Resources/Plants/PineFurnace/ShulkFurnace/ShulkFurnaceprefab.prefab', (198632457200066912,)): ('28a48bdf09c66032c478ee7562fe758be8957ec21673b8c37533e2f506c2a311', 7638), (1225, 'Resources/Plants/PineFurnace/IceFurnace/IceFurnaceprefab.prefab', (198472185465350827,)): ('87502009d729d093bf30f4e2be0aa597c3c3c5602ac1a25249b5afc3b890ecd4', 7639), (1226, 'Resources/Plants/PineFurnace/WaterFurnace/WaterFurnaceprefab.prefab', (198320256170494724,)): ('46a142209d6d493d3218cfd4a8017a3a88ef30e84671d79bff55ac602e907757', 7640), (1265, 'Resources/Plants/PineFurnace/BambooFurnace/BambooFurnaceprefab.prefab', (198977153420339851,)): ('5ca19961906d6f5c9e1e7d5c8a72b1d854f72d71f50fb47086d4f3a7b15c18a9', 7641), (1480, 'Resources/Plants/PineFurnace/ThronsFurnace/ThronsFurnaceprefab.prefab', (198256069497284392,)): ('411076e4bde7204572c6c0ab76577094aa875b9869ef6a731a6e92ddff345277', 7642), (1481, 'Resources/Plants/PineFurnace/TumbleFurnace/TumbleFurnaceprefab.prefab', (198336590748365959,)): ('9593d016f74ddde466a5921ad8e3b638c2844ec47e8252bd0c90c1a6c4370900', 7643), (1482, 'Resources/Plants/PineFurnace/TumbleFurnace/SwordFurnaceprefab.prefab', (198336590748365959,)): ('8a48040431c5d0fd3138fe86049ea69318dec0d0670f751ab39b42fcd222094a', 7644), (1483, 'Resources/Plants/PineFurnace/TumbleFurnace/ShieldFurnaceprefab.prefab', (198336590748365959,)): ('e4fbf8cef691c80d17bb72141ab6d23a32971cb7c05eab8cd7be512b638ce859', 7645)})
  actor_scopes.update({(1004, 'Resources/Plants/_Mixer/NutShooter/NutShooterprefab.prefab', (198694121525821480,)): ('fd0bac6238958e0d719f066bf920cb8f32f8e3624f29ac7c9766d9521cdba871', 7646), (1004, 'Resources/Plants/_Mixer/NutShooter/NutShooterprefab.prefab', (198900271049623953,)): ('fd0bac6238958e0d719f066bf920cb8f32f8e3624f29ac7c9766d9521cdba871', 7647)})
  expected=actor_scopes.get((source_id,prefab,tuple(scope_ids or [])))
  if expected is None or row['sourcePrefabSha256']!=expected[0] or row.get('cacheResourceKind')!=expected[1]:raise ValueError('source41 ordinary actor exact kind/prefab/PS/cache differs')
 elif row.get('ownerDomain')=='nativeSource41NpcCherry':
  if source_id!=14 or prefab!='Resources/particle/prefabs/BombCloudSmall.prefab' or scope_ids is not None or row['sourcePrefabSha256']!='91f31a986a2861d0a2793595c618e838649b4aa5df6bc2bc430751502e87218a' or row.get('cacheResourceKind')!=9015 or not factory_pose or factory_pose.get('sourceKind')!=14:raise ValueError('source41 pooled cherry14 exact material/factory owner differs')
 elif row.get('ownerDomain')=='nativeSource41NpcDeaths':
  if source_id!=54 or prefab!='Resources/particle/prefabs/MachineExplodeBrown.prefab' or scope_ids is not None or row['sourcePrefabSha256']!='e3fe08cd3016f7e42ca719065f45b14accca674a6e10c35aeef366d6ae040316' or row.get('cacheResourceKind')!=9014 or not factory_pose or factory_pose.get('sourceKind')!=54:raise ValueError('source41 NPC death54 exact material/factory owner differs')
 elif source_id in (91,92,93,94):
  exact={91: ('Resources/particle/prefabs/Fume_magnet.prefab', '3d64f9913d70e75d1e5736903628ce273e5d8a5c3ada446717fe0dd1cb1defd2', 8991), 92: ('Resources/particle/prefabs/Fume_iron.prefab', '3703845546c04f71dda46f7f576555191196eecb41c07830ca9bdf81cf2301e7', 8992), 93: ('Resources/particle/prefabs/Fume_helmet.prefab', '8e612dd9e7df7eabc9fd8abca61e87ce1c55dae012503300f34887de60e8dc8e', 8993), 94: ('Resources/particle/prefabs/Fume_garlic.prefab', 'ee34a9452e2b40bf0fec575be6655b55c05e7e5ea8e86a429f74ecaf9648c274', 8994)}
  if scope_ids is not None or not factory_pose or factory_pose.get('sourceKind')!=source_id or (prefab,row['sourcePrefabSha256'],row.get('cacheResourceKind'))!=exact[source_id]:raise ValueError('source41 Fume finite material/factory owner differs')
 elif source_id in (19,21,30):
  if scope_ids is not None or factory_pose is None:raise ValueError('source41 Fume material requires proven direct Y90 factory')
 elif source_id in (7011,7012,7013,7014):
  # Exact source4.1 WallNut damage-stage PS closures; preserve all other owners.
  bite_scopes={7011: ('Resources/Plants/WallNut/CornNut/CornNutprefab.prefab', 'a491bbc436cd80897f841858d68bb328b80d4722bd71a185274737fc943b5c6b', 198313026266067498), 7012: ('Resources/Plants/WallNut/CornNut/CornNutprefab.prefab', 'a491bbc436cd80897f841858d68bb328b80d4722bd71a185274737fc943b5c6b', 198946936116752871), 7013: ('Resources/Plants/WallNut/MoneyNut/SilverNutprefab.prefab', '15dcf4cf0abe4b80887df4922761074ad70cb3b7483b066a22255265b65b950a', 198336590748365959), 7014: ('Resources/Plants/WallNut/MoneyNut/SilverNutprefab.prefab', '15dcf4cf0abe4b80887df4922761074ad70cb3b7483b066a22255265b65b950a', 198313026266067498)}
  expected_prefab,expected_sha,expected_ps=bite_scopes[source_id]
  if prefab!=expected_prefab or row['sourcePrefabSha256']!=expected_sha or scope_ids!=[expected_ps]:raise ValueError('source41 Bite2 embedded owner binding differs')
 elif 7100<=source_id<=7105:
  snow={7100: ('Resources/zombies/_prefab/SnowConeZombie.prefab', [198393105877652414]), 7101: ('Resources/zombies/_prefab/SnowConeZombie.prefab', [198574190619683098]), 7102: ('Resources/zombies/_prefab/SnowNormalZombie.prefab', [198689364072382846]), 7103: ('Resources/zombies/_prefab/SnowNormalZombie.prefab', [198094320201520353]), 7104: ('Resources/zombies/_prefab/SnowBucketZombie.prefab', [198499726237547504]), 7105: ('Resources/zombies/_prefab/SnowBucketZombie.prefab', [198121005239445321])}
  if (prefab,scope_ids)!=snow[source_id]:raise ValueError('source41 Snow exact prefab/PS owner differs')
 elif source_id in (18,20,40):
  field_scopes={(18, 'Resources/background/prefab/Snow.prefab', (198291844617409189,)): ('f71648bcfc73ea98fbe22679601b3df756bd75b996affca603deaf937a141e34', 7500), (18, 'Resources/background/prefab/Snow.prefab', (198833703512093738,)): ('f71648bcfc73ea98fbe22679601b3df756bd75b996affca603deaf937a141e34', 7501), (20, 'Resources/background/prefab/Snow_6.prefab', (198107629493147155,)): ('53d6027e152330cb2a5ea89e3cfe24827bf0f0e2984c9c79ffcd4729e288ac34', 7502), (20, 'Resources/background/prefab/Snow_6.prefab', (198726790013014859,)): ('53d6027e152330cb2a5ea89e3cfe24827bf0f0e2984c9c79ffcd4729e288ac34', 7503), (40, 'Resources/background/prefab/NightSnow.prefab', (198217368724061974,)): ('978960c8b3bf044eaf051a30f185ddfff29193efe94d4f5cade28aea819af9d6', 7504), (40, 'Resources/background/prefab/NightSnow.prefab', (198060945828524476,)): ('978960c8b3bf044eaf051a30f185ddfff29193efe94d4f5cade28aea819af9d6', 7505)}
  actual=(prefab,tuple(scope_ids or []));pinned=field_scopes.get((source_id,*actual))
  if pinned is None or row['sourcePrefabSha256']!=pinned[0] or row.get('cacheResourceKind')!=pinned[1] or row.get('ownerDomain')!='nativeBoardField41' or row.get('sourceFieldScene')!=source_id:raise ValueError('source41 field exact scene/cache/prefab/PS differs')
 elif source_id in (7200,7201):
  miasma={7200:('Resources/Particle/Prefabs/Miasma.prefab','3d0e3e2ebc87da9ffc14d3627f82b7d8a77074675951e7139e95ca5a568c072c'),7201:('Resources/Particle/Prefabs/Miasma2.prefab','bac66bd23779155957480a5669a0d37ce88d809b44433420f50933833d73cb0e')}
  expected,expected_sha=miasma[source_id]
  if (prefab,scope_ids)!=(expected,[198243736805655561]) or row['sourcePrefabSha256']!=expected_sha or row.get('ownerDomain')!='worldMiasmas41':raise ValueError('source41 exact Miasma PS owner differs')
 elif not 7000<=source_id<=7010 or scope_ids is None:raise ValueError('source41 embedded material outside reserved cohort')
 saved=block(mt,'m_SavedProperties');floats=block(saved,'m_Floats');texture=block(block(saved,'m_TexEnvs'),'_MainTex')
 if e.vector(texture,'m_Scale')!={'x':1.,'y':1.} or e.vector(texture,'m_Offset')!={'x':0.,'y':0.}:raise ValueError('source41 material UV is not identity')
 if shader=='b4ffd20ff7792f447b3ba009dcb9a101':
  if row['oldShaderGuid']!='9b96bf551cb095c48a0cf08916b3d634' or shaderhash!='39eb05c5d704c20d9fe845ed01d0206f0468477feaec635a06d3b705518a51cc':raise ValueError('source41 Sprite-Lit source identity differs')
  colors=block(saved,'m_Colors')
  if any(e.vector(colors,key)!={'r':1.,'g':1.,'b':1.,'a':1.}for key in ('_Color','_Flip','_RendererColor')) or float(e.required(floats,'_EnableExternalAlpha'))!=0:raise ValueError('source41 Sprite-Lit material tint differs')
  policy={'oldGuid':row['oldShaderGuid'],'newGuid':shader,'sourceShaderBytesIdentical':True,'materialNormalizedShaderGuidSha256':row['normalizedMaterialSha256'],'policy':'existing native-alpha compatibility projection only; compiled URP/HDR/soft-particle behavior not equivalent'}
 elif shader=='0cc768990b7351a42bffa8216f48f775':
  if source_id not in (7001,7002) or row['oldShaderGuid']!='bec799651b2ac204aa54e4b93aaa2d42' or shaderhash!='b592f06d8ca020c8aa029d80bf7b77d11acb281a4051a17ebc491f69e4588f34' or float(e.required(floats,'_Brightness'))!=1 or float(e.required(floats,'_Transparent'))!=1 or block(saved,'m_Colors').strip()not in ('','{}'):raise ValueError('source41 SuperTorch brightness profile differs')
  stencil={key:float(e.required(floats,key))for key in ('_StencilRef','_StencilComp','_StencilOp')}
  if stencil!={'_StencilRef':1.,'_StencilComp':3.,'_StencilOp':0.}:raise ValueError('source41 SuperTorch stencil metadata differs')
  policy={'sourceShaderBytesIdentical':False,'sourceBlendProven':False,'sourceStencil':stencil,'sourceStencilDecoded':False,'sourceStencilEquivalent':False,'policy':'explicit native-alpha compatibility projection only; compiled stencil test/pipeline NOT decoded or equivalent; core visibility requires native inspection','materialNormalizedShaderGuidSha256':row['normalizedMaterialSha256']}
 else:raise ValueError('unsupported source41 material shader')
 policy['profileSha256']=hashlib.sha256(raw).hexdigest();policy['sourceShaderTextIsDummy']='DummyShaderTextExporter'in shaderpath.read_text(encoding='utf-8');return policy



def projected_rectangle(assets,prefab,trans,objects,tid,shape,pose_model,stationary_launch=False,factory_root_rotation=None):
 if pose_model is None:
  if factory_root_rotation is None:raise ValueError('rectangle projection needs complete source model pose proof')
  docs=e.documents((assets/prefab).read_text(encoding='utf-8'));
  if len(docs)!=4 or sorted(k for k,_,_ in docs)!=[1,4,198,199]:raise ValueError('factory rectangle needs complete single-root particle-only source')
  model_path=None;model={'sourcePrefab':prefab,'sources':[{'path':prefab,'sha256':hashlib.sha256((assets/prefab).read_bytes()).hexdigest()}],'clips':{}}
 else:model_path=pathlib.Path(pose_model);model=json.loads(model_path.read_text(encoding='utf-8-sig'))
 source_hash=hashlib.sha256((assets/prefab).read_bytes()).hexdigest()
 if model['sourcePrefab']!=prefab or not any(s['path']==prefab and s['sha256']==source_hash for s in model['sources']):raise ValueError('rectangle model source hash differs')
 def mul(a,b):return [[sum(a[r][k]*b[k][c] for k in range(3)) for c in range(3)] for r in range(3)]
 def rotation(q):
  x,y,z,w=[q[k] for k in ['x','y','z','w']];n=math.sqrt(x*x+y*y+z*z+w*w)
  if not math.isfinite(n) or n<1e-8:raise ValueError('invalid rectangle source quaternion')
  x,y,z,w=[v/n for v in [x,y,z,w]]
  return [[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]]
 chain=[];cursor=tid
 while cursor:
  t=trans[cursor];chain.append((cursor,t));cursor=e.reference(t,'m_Father')
 chain.reverse();paths=[];records=[];basis=[[1.,0.,0.],[0.,1.,0.],[0.,0.,1.]]
 for index,(fileid,t) in enumerate(chain):
  paths.append('' if index==0 else '/'.join([e.required(objects[e.reference(v,'m_GameObject')],'m_Name')for _,v in chain[1:index+1]]))
  q=factory_root_rotation if index==0 and factory_root_rotation is not None else e.vector(t,'m_LocalRotation');scale=e.vector(t,'m_LocalScale');records.append({'position':e.vector(t,'m_LocalPosition'),'rotation':q,'scale':scale})
  basis=mul(basis,rotation(q))
 for clip in model['clips'].values():
  for curve in clip['curves']:
   if curve['path'] in paths and curve['kind'] in ('euler','rotation','quaternion'):raise ValueError('animated rectangle ancestor rotation requires live basis adapter')
   if curve['path']==paths[-1] and curve['kind']=='scale':raise ValueError('animated rectangle PS local scale requires live basis adapter')
 local=records[-1]['scale'];basis=[[basis[r][c]*local['xyz'[c]] for c in range(3)] for r in range(3)]
 scale=e.vector(shape,'m_Scale');half=[scale['x']*.5,scale['y']*.5]
 if min(half)<=0 or scale['z']!=0:raise ValueError('invalid source rectangle dimensions')
 axes=[[basis[r][i]*half[i] for r in range(2)]for i in range(2)]
 for x,y in axes:
  if abs(x)>1e-6 and abs(y)>1e-6:raise ValueError('skew/rotated rectangle projection unsupported')
 if sum(abs(v[0])>1e-6 for v in axes)>1 or sum(abs(v[1])>1e-6 for v in axes)>1:raise ValueError('overlapping rectangle projection coordinates unsupported')
 launch=[basis[0][2],basis[1][2]]
 if math.hypot(*launch)<1e-6 and not stationary_launch:raise ValueError('rectangle launch normal has zero native projection')
 return {'basis':basis,'halfSize':half,'normal':[0,0,1],'scalingMode':1,'ancestorTrs':records,'staticAncestorRotations':True,'staticParticleScale':True,'offset':[0,0,0],'shapeRotation':[0,0,0],'sourceModelSha256':hashlib.sha256(model_path.read_bytes()).hexdigest() if model_path is not None else None,'sourcePrefabSha256':source_hash,'ancestorPaths':paths,'sourceProjectionPolicy':'Unity Local1: full ancestor rotation, only PS own local scale; actual node point supplies translation','sourceScalingModeReference':'https://docs.unity3d.com/kr/6000.0/ScriptReference/ParticleSystemScalingMode.Local.html'}


def projected_circle(assets,prefab,trans,objects,tid,shape,pose_model):
 if pose_model is None:raise ValueError('moving circle needs complete source model pose proof')
 model_path=pathlib.Path(pose_model);model=json.loads(model_path.read_text(encoding='utf-8-sig'));source_hash=hashlib.sha256((assets/prefab).read_bytes()).hexdigest()
 if model['sourcePrefab']!=prefab or not any(x['path']==prefab and x['sha256']==source_hash for x in model['sources']):raise ValueError('moving circle model source hash differs')
 chain=[];cursor=tid
 while cursor:chain.append((cursor,trans[cursor]));cursor=e.reference(trans[cursor],'m_Father')
 chain.reverse();paths=[];records=[]
 for index,(_,t) in enumerate(chain):
  path='' if index==0 else '/'.join(e.required(objects[e.reference(v,'m_GameObject')],'m_Name')for _,v in chain[1:index+1]);paths.append(path)
  q=e.vector(t,'m_LocalRotation')
  if q!={'x':0.,'y':0.,'z':0.,'w':1.}:raise ValueError('moving circle currently requires identity ancestor rotations')
  records.append({'position':e.vector(t,'m_LocalPosition'),'rotation':q,'scale':e.vector(t,'m_LocalScale')})
 for clip in model['clips'].values():
  for curve in clip['curves']:
   if curve['path'] in paths and curve['kind'] in ('euler','rotation','quaternion'):raise ValueError('animated moving-circle ancestor rotation')
   if curve['path']==paths[-1] and curve['kind']=='scale':raise ValueError('animated moving-circle PS local scale')
 if records[-1]['scale']!={'x':1.,'y':1.,'z':1.}or e.vector(shape,'m_Scale')!={'x':1.,'y':1.,'z':1.}:raise ValueError('moving circle finite unit local/shape scale differs')
 return {'policy':'sourceCircleDiskXY269','scalingMode':1,'ancestorTrs':records,'ancestorPaths':paths,'staticAncestorRotations':True,'staticParticleScale':True,'sourceModelSha256':hashlib.sha256(model_path.read_bytes()).hexdigest(),'sourcePrefabSha256':source_hash,'radialDistribution':'sqrtUniformArea','velocityDirection':'sameRadialAngle','RNG':'native particle samples, statistical geometry; Unity internal RNG stream not reproduced'}

def projected_torus(assets,prefab,trans,objects,tid,shape,pose_model):
 if pose_model is None:raise ValueError('torus projection requires source model pose proof')
 model_path=pathlib.Path(pose_model);model=json.loads(model_path.read_text(encoding='utf-8-sig'));source_hash=hashlib.sha256((assets/prefab).read_bytes()).hexdigest()
 if model['sourcePrefab']!=prefab or not any(x['path']==prefab and x['sha256']==source_hash for x in model['sources']):raise ValueError('torus model source hash differs')
 chain=[];cursor=tid
 while cursor:chain.append((cursor,trans[cursor]));cursor=e.reference(trans[cursor],'m_Father')
 chain.reverse();paths=[];records=[]
 for index,(_,t) in enumerate(chain):
  path='' if index==0 else '/'.join(e.required(objects[e.reference(v,'m_GameObject')],'m_Name')for _,v in chain[1:index+1]);paths.append(path)
  records.append({'position':e.vector(t,'m_LocalPosition'),'rotation':e.vector(t,'m_LocalRotation'),'scale':e.vector(t,'m_LocalScale')})
 for clip in model['clips'].values():
  for curve in clip['curves']:
   if curve['path'] in paths and curve['kind'] in ('euler','rotation','quaternion'):raise ValueError('animated torus ancestor rotation requires live basis')
   if curve['path']==paths[-1] and curve['kind']=='scale':raise ValueError('animated torus PS local scale requires live basis')
 radius=float(e.required(block(shape,'radius'),'value'));tube=float(e.required(shape,'donutRadius'));arc=block(shape,'arc')
 if not 0<tube<radius<=20 or float(e.required(shape,'radiusThickness'))!=1 or float(e.required(arc,'value'))!=360 or int(e.required(arc,'mode'))!=0 or float(e.required(arc,'spread'))!=0 or e.required(shape,'alignToDirection')!='0' or e.reference(shape,'m_Texture')!=0:raise ValueError('torus requires full untextured random volume, 0<tube<major radius, without aligned spin')
 return {'policy':'sourceDonut17VolumeXY269','scalingMode':1,'ancestorTrs':records,'ancestorPaths':paths,'staticAncestorRotations':True,'staticParticleScale':True,'sourceModelSha256':hashlib.sha256(model_path.read_bytes()).hexdigest(),'sourcePrefabSha256':source_hash,'ringPlane':'XY','ringAxis':[0,0,1],'volumeDistribution':'uniformTorusVolume','velocityDirection':'outwardFromCentralRing','RNG':'native three uniform samples; Unity internal RNG stream is not reproduced'}

def export(assets,prefab,output,source_id,scope_ids=None,pose_model=None,guid_lookup=None,factory_identity_root=False,source_material_profile=None,source_factory_pose_proof=None,guid_lookup_complete=False):
 assets=pathlib.Path(assets);output=pathlib.Path(output);output.mkdir(parents=True,exist_ok=True)
 used=set();guids=dict(guid_lookup)if guid_lookup is not None else{}
 def read(p):used.add(p);return p.read_text(encoding='utf-8')
 def resolve(g):
  if guid_lookup is not None and g in guids:
   meta=pathlib.Path(str(guids[g])+'.meta')
   if not re.search(r'^guid: '+re.escape(g)+r'$',meta.read_text(encoding='utf-8'),re.M):raise ValueError('preindexed source GUID differs '+g)
   used.add(meta)
  if g not in guids:
   if guid_lookup_complete:raise ValueError('GUID absent from supplied complete source index: '+g)
   r=subprocess.run(['rg','-l','--glob','*.meta','^guid: '+g+'$',str(assets)],capture_output=True,text=True,encoding='utf-8',check=False)
   found=[pathlib.Path(x) for x in r.stdout.splitlines()]
   if len(found)!=1:raise ValueError('ambiguous source GUID '+g)
   used.add(found[0]);guids[g]=found[0].with_suffix('')
  return guids[g]
 factory_rotation,factory_pose=None,None
 if source_factory_pose_proof is not None:
  if scope_ids is not None or factory_identity_root:raise ValueError('source41 direct factory pose cannot combine with embedded/identity root')
  factory_rotation,factory_pose=source41_factory_pose(source_factory_pose_proof,assets,prefab,source_id)
 docs=e.documents(read(assets/prefab));cherry_sort_keys,cherry_sort_proof=None,None
 if source_id==14 and factory_pose is not None and scope_ids is None:cherry_sort_keys,cherry_sort_proof=source41_pooled_cherry14_sorting(assets,prefab,source_id,docs,factory_pose)
 allowed={1,4,198,199,210} if (factory_identity_root or cherry_sort_proof is not None) and scope_ids is None else {1,4,198,199}
 if scope_ids is None and any(k not in allowed for k,_,_ in docs):raise ValueError('unsupported source effect component')
 if source_material_profile is not None and scope_ids is not None and(not scope_ids or len(scope_ids)!=len(set(scope_ids))or not set(scope_ids).issubset({i for k,i,_ in docs if k==198})):raise ValueError('source41 embedded PS scope is not actual source')
 objects={i:t for k,i,t in docs if k==1};trans={i:t for k,i,t in docs if k==4}
 root=next(i for i,t in trans.items() if not e.reference(t,'m_Father'))
 if factory_identity_root and scope_ids is not None:raise ValueError('factory pose applies only to standalone CreateParticle.SetParticle births')
 root_groups=[]
 for typ,ident,body in docs:
  if typ!=210:continue
  if scope_ids is not None or not factory_identity_root:continue
  if len(root_groups) or e.reference(body,'m_GameObject')!=e.reference(trans[root],'m_GameObject') or e.required(body,'m_Enabled')!='1' or e.required(body,'m_SortAtRoot')!='0':raise ValueError('standalone source SortingGroup must be one enabled static root group')
  ps_owners=[e.reference(b,'m_GameObject')for k,i,b in docs if k==198];render_owners=[e.reference(b,'m_GameObject')for k,i,b in docs if k==199]
  if len(ps_owners)!=len(set(ps_owners)) or sorted(ps_owners)!=sorted(render_owners) or set(ps_owners)!=set(objects):raise ValueError('standalone source SortingGroup requires complete particle-only owner coverage')
  order=int(e.required(body,'m_SortingOrder'));layer=int(e.required(body,'m_SortingLayer'));layer_id=int(e.required(body,'m_SortingLayerID'))
  if abs(order)>1000000 or not(-2147483648<=layer_id<=2147483647)or layer<0 or layer>32767:raise ValueError('invalid standalone source SortingGroup bounds')
  root_groups.append({'sourceFileId':ident,'sourceGameObjectFileId':e.reference(body,'m_GameObject'),'sortingLayerID':layer_id,'sortingLayerIndex':layer,'sortingOrder':order,'serializedSortingGroup':body,'sha256':hashlib.sha256(body.encode()).hexdigest(),'nativeOrderContract':'caller must preserve this root sorting layer/order in the actual native system render order'})

 # CreateParticle.SetParticle444630 supplies Quaternion.identity to Instantiate.
 # Preserve the prefab bytes as evidence, but sample the real spawned root pose.
 original_root_rotation=e.vector(trans[root],'m_LocalRotation')
 def effective_rotation(tid):return factory_rotation if factory_rotation is not None and tid==root else {'x':0.,'y':0.,'z':0.,'w':1.} if factory_identity_root and tid==root else e.vector(trans[tid],'m_LocalRotation')
 children=[int(x) for x in re.findall(r'fileID: (-?\d+)',block(trans[root],'m_Children'))]
 if scope_ids is None and len(trans)!=len(children)+1:raise ValueError('nested particle transform hierarchy needs composed export')
 root_scale=e.vector(trans[root],'m_LocalScale') if scope_ids is None else {'x':1.,'y':1.,'z':1.}
 if max(root_scale.values())-min(root_scale.values())>1e-6 or min(root_scale.values())<=0 or (scope_ids is None and factory_rotation is None and effective_rotation(root)!={'x':0.,'y':0.,'z':0.,'w':1.}):raise ValueError('nonuniform/rotated source root requires composed projection')
 ps={e.reference(t,'m_GameObject'):t for k,_,t in docs if k==198};render={e.reference(t,'m_GameObject'):t for k,_,t in docs if k==199}
 emitters=[];sprite_cache={};sources=[]
 selected=[i for i,t in trans.items() if any(k==198 and j in scope_ids and e.reference(v,'m_GameObject')==e.reference(t,'m_GameObject') for k,j,v in docs)] if scope_ids is not None else [root]+children
 for ordinal,tid in enumerate(selected):
  if e.reference(trans[tid],'m_GameObject') not in ps:continue
  t=trans[tid];oid=e.reference(t,'m_GameObject');p=ps[oid];r=render[oid]
  enabled=[]
  for module in re.findall(r'^  ([A-Z]\w+Module):',p,re.M):
   if e.field(block(p,module),'enabled')=='1':enabled.append(module)
  supported={'InitialModule','EmissionModule','ShapeModule','SizeModule','UVModule','ColorModule','VelocityModule','ForceModule','RotationModule','CollisionModule','TrailModule'}
  trail=trail_profile(p,r,block,e.required,constant,scalar_curve,initial_color) if 'TrailModule'in enabled else None
  if set(enabled)-supported:raise ValueError('unsupported enabled modules '+str(set(enabled)-supported))
  if e.required(p,'simulationSpeed')!='1' or e.required(p,'useUnscaledTime')!='0':raise ValueError('source loop/time module needs adapter')
  init=block(p,'InitialModule');emission=block(p,'EmissionModule');shape=block(p,'ShapeModule');uv=block(p,'UVModule');size=block(p,'SizeModule')
  if e.required(init,'size3D')!='0' or e.required(init,'rotation3D')!='0' or constant(init,'gravityModifier')!=0:raise ValueError('unsupported initial3D/gravity')
  if constant(emission,'rateOverDistance')!=0:raise ValueError('distance emission needs adapter')
  bursts=[]
  if int(e.required(emission,'m_BurstCount')):
   b=block(emission,'m_Bursts')
   for burst in re.split(r'^    - serializedVersion: 2\n',b,flags=re.M)[1:]:
    if float(e.required(burst,'time'))!=0 or int(e.required(burst,'cycleCount'))!=1 or float(e.required(burst,'probability'))!=1:raise ValueError('only deterministic birth bursts supported')
    bursts.append(constant(burst,'countCurve'))
   if len(bursts)!=int(e.required(emission,'m_BurstCount')):raise ValueError('burst count differs')
  scale={k:v*root_scale['x'] for k,v in e.vector(t,'m_LocalScale').items()} if tid!=root else root_scale
  if min(scale.values())<=0:raise ValueError('invalid source particle local scale')
  record={'nodeName':e.required(objects[oid],'m_Name'),'nodeIndex':ordinal-1,'sourceTransformFileId':tid,'sourcePosition':{k:v*root_scale['x'] for k,v in e.vector(t,'m_LocalPosition').items()} if scope_ids is None and tid!=root else {'x':0.,'y':0.,'z':0.},'sourceRotation':effective_rotation(tid),'sourceScale':scale,'sourceActive':True if scope_ids is not None else bool(int(e.required(objects[oid],'m_IsActive'))),'rendererEnabled':bool(int(e.required(r,'m_Enabled'))),'duration':float(e.required(p,'lengthInSec')),'delay':constant(p,'startDelay'),'lifetime':range_value(init,'startLifetime')[1],'speed':signed_range(init,'startSpeed')[1],'size':range_value(init,'startSize')[1],'rotation':signed_range(init,'startRotation')[1],'rate':constant(emission,'rateOverTime'),'maxActive':int(e.required(init,'maxNumParticles')),'sourceStopAction':int(e.required(p,'stopAction')),'sourceSimulationSpace':int(e.required(p,'moveWithTransform')),'sourceScalingMode':int(e.required(p,'scalingMode')),'enabledModules':enabled,'sizeCurve':[[0,1],[1,1]],'shape':{'type':-1,'radius':0,'scale':{'x':1,'y':1,'z':1},'angle':0},'sprite':None,'material':e.required(r,'m_Materials')}
  col=block(init,'startColor')
  colors=initial_color(col);record['color']=colors[-1]
  if len(colors)==2:
   record['initialColorRange']=colors;record['serializedInitialColor']=col
   record['initialColorPolicy']='source two-color endpoints; native birth channel ranges, Unity coupled RGBA random factor not reproduced'
  if int(e.required(p,'prewarm')):
   if e.required(p,'looping')!='1':raise ValueError('prewarm requires source looping')
   record['sourcePrewarm']=True
  record['looping']=bool(int(e.required(p,'looping')));record['lifetimeRange']=range_value(init,'startLifetime');record['speedRange']=signed_range(init,'startSpeed');record['rotationRange']=signed_range(init,'startRotation');record['emissionEnabled']='EmissionModule' in enabled;record['sourceEmissionRate']=record['rate'];record['rate']=record['rate'] if record['emissionEnabled'] else 0;record['forceCurves']=force_curves(block(p,'ForceModule')) if 'ForceModule' in enabled else None;record['spinCurves']=rotation_curve(block(p,'RotationModule')) if 'RotationModule' in enabled else None
  record['sizeRange']=range_value(init,'startSize');record['burstCount']=sum(bursts);record['colorCurve']=color_curve(block(p,'ColorModule')) if 'ColorModule' in enabled else [[0,1,1,1,1],[1,1,1,1,1]]
  if 'ColorModule' in enabled and int(e.required(block(block(block(p,'ColorModule'),'gradient'),'maxGradient'),'m_Mode'))==1:record['colorInterpolation']='fixed'
  if 'ColorModule' in enabled and int(e.required(block(block(block(p,'ColorModule'),'gradient'),'maxGradient'),'m_Mode'))==2:
   record['nativeGradientCompatibility']='PerceptualBlend source keys retained; native linear RGB/alpha projection, not perceptual color-space parity; constant RGB remains invariant'
  if 'CollisionModule' in enabled:
   record['collision']=collision_profile(block(p,'CollisionModule'));record['serializedCollisionModule']=block(p,'CollisionModule')
  record['speedCurve']=velocity_curve(block(p,'VelocityModule')) if 'VelocityModule' in enabled else [[0,1,0,0],[1,1,0,0]]
  if 'VelocityModule' in enabled:
   velocity=block(p,'VelocityModule');record['velocityCurves']={'axes':[range_curve(block(velocity,k)) for k in ['x','y','z']],'orbitalZ':range_curve(block(velocity,'orbitalZ')),'world':bool(int(e.required(velocity,'inWorldSpace')))}
  if trail:record['trail']=trail
  record['serializedSourceParticleSystem']=p
  if record['sourceScalingMode']!=1 or e.reference(p,'moveWithCustomTransform')!=0:raise ValueError('source scaling/custom space requires adapter')
  if 'ShapeModule' in enabled:
   ty=int(e.required(shape,'type'))
   random=float(e.required(shape,'randomDirectionAmount'));compat=ty==4 and random==1
   if ty not in (0,4,5,10,18,12,17) or not compat and(e.vector(shape,'m_Position')!={'x':0.,'y':0.,'z':0.} or e.vector(shape,'m_Rotation')!={'x':0.,'y':0.,'z':0.}):raise ValueError('unsupported shape type/offset')
   for k in ['randomDirectionAmount','sphericalDirectionAmount','randomPositionAmount']:
    if float(e.required(shape,k))!=0 and not(compat and k=='randomDirectionAmount'):raise ValueError('unsupported shape '+k)
   record['shape']={'type':ty,'radius':float(e.required(block(shape,'radius'),'value')),'scale':e.vector(shape,'m_Scale'),'angle':float(e.required(shape,'angle'))}
   if compat:
    record['shape'].update(position=e.vector(shape,'m_Position'),rotation=e.vector(shape,'m_Rotation'),randomDirectionAmount=1,
     nativeCompatibility='source Cone4 with fully randomized direction -> native2D CIRCLE radial/angular projection; source 3D cone/random coupling and projected ellipse differ, actual offset/rotation/scale retained')
   if ty==17:
    record['shape'].update(donutRadius=float(e.required(shape,'donutRadius')),radiusThickness=1,arc=360,projectedTorus=projected_torus(assets,prefab,trans,objects,tid,shape,pose_model))
   if ty==12:
    if not trail and (source_id,prefab,tuple(scope_ids or [])) not in {(40, 'Resources/background/prefab/NightSnow.prefab', (198060945828524476,)), (40, 'Resources/background/prefab/NightSnow.prefab', (198217368724061974,)), (18, 'Resources/background/prefab/Snow.prefab', (198291844617409189,)), (18, 'Resources/background/prefab/Snow.prefab', (198833703512093738,)), (20, 'Resources/background/prefab/Snow_6.prefab', (198726790013014859,)), (20, 'Resources/background/prefab/Snow_6.prefab', (198107629493147155,))}:raise ValueError('SingleSidedEdge owner is not a proven trail/field')
    record['shape']['projectedEdge']=projected_edge(assets,prefab,trans,objects,tid,shape,pathlib.Path(pose_model) if pose_model else None,e.reference,e.required,e.vector)
   if ty==18:
    # Miasma2's identity frame launches along source Z only. The existing
    # native rectangle compiler projects that normal to zero XY speed.
    zero_xy_miasma=source_id==7201 and prefab=='Resources/Particle/Prefabs/Miasma2.prefab' and scope_ids==[198243736805655561]
    record['shape']['projectedRectangle']=projected_rectangle(assets,prefab,trans,objects,tid,shape,pose_model,record['speedRange']==[0.,0.] or zero_xy_miasma,factory_rotation)
    if zero_xy_miasma:record['shape']['projectedRectangle']['zeroPlanarLaunchPolicy']='source identity +Z launch retained; XY velocity is zero, source depth motion and URP intersections are outside native2D projection'
   if ty==10:
    arc=block(shape,'arc')
    if record['speed']!=0:
     furnace_scopes={(1480, 'Resources/Plants/PineFurnace/ThronsFurnace/ThronsFurnaceprefab.prefab', (198256069497284392,), '411076e4bde7204572c6c0ab76577094aa875b9869ef6a731a6e92ddff345277'), (1265, 'Resources/Plants/PineFurnace/BambooFurnace/BambooFurnaceprefab.prefab', (198977153420339851,), '5ca19961906d6f5c9e1e7d5c8a72b1d854f72d71f50fb47086d4f3a7b15c18a9'), (1226, 'Resources/Plants/PineFurnace/WaterFurnace/WaterFurnaceprefab.prefab', (198320256170494724,), '46a142209d6d493d3218cfd4a8017a3a88ef30e84671d79bff55ac602e907757'), (35, 'Resources/Plants/PineFurnace/PineFurnaceprefab.prefab', (198977153420339851,), '89607f5a96d8c998c04dbf93cb3af39e47ea3cc2879c7ddca26706593d4c0048'), (1482, 'Resources/Plants/PineFurnace/TumbleFurnace/SwordFurnaceprefab.prefab', (198336590748365959,), '8a48040431c5d0fd3138fe86049ea69318dec0d0670f751ab39b42fcd222094a'), (1483, 'Resources/Plants/PineFurnace/TumbleFurnace/ShieldFurnaceprefab.prefab', (198336590748365959,), 'e4fbf8cef691c80d17bb72141ab6d23a32971cb7c05eab8cd7be512b638ce859'), (1225, 'Resources/Plants/PineFurnace/IceFurnace/IceFurnaceprefab.prefab', (198472185465350827,), '87502009d729d093bf30f4e2be0aa597c3c3c5602ac1a25249b5afc3b890ecd4'), (1223, 'Resources/Plants/PineFurnace/SpruceFurnace/SpruceFurnaceprefab.prefab', (198632457200066912,), 'a900a5d3cdde724dd2e222f54f9690587df75757c604a9cf3b215b0d726bf2d4'), (1481, 'Resources/Plants/PineFurnace/TumbleFurnace/TumbleFurnaceprefab.prefab', (198336590748365959,), '9593d016f74ddde466a5921ad8e3b638c2844ec47e8252bd0c90c1a6c4370900'), (1224, 'Resources/Plants/PineFurnace/ShulkFurnace/ShulkFurnaceprefab.prefab', (198632457200066912,), '28a48bdf09c66032c478ee7562fe758be8957ec21673b8c37533e2f506c2a311')}
     if (source_id,prefab,tuple(scope_ids or []),hashlib.sha256((assets/prefab).read_bytes()).hexdigest())not in furnace_scopes:raise ValueError('moving circle owner is not a proven finite source profile')
     if effective_rotation(tid)!={'x':0.,'y':0.,'z':0.,'w':1.}or float(e.required(shape,'radiusThickness'))!=1 or float(e.required(arc,'value'))!=360 or int(e.required(arc,'mode'))!=0 or float(e.required(arc,'spread'))!=0 or e.required(shape,'alignToDirection')!='0':raise ValueError('moving circle requires full identity disk without aligned spin')
     if record['enabledModules']!=['InitialModule','ShapeModule','EmissionModule','SizeModule','ColorModule','UVModule']:raise ValueError('moving circle finite modules differ')
     record['shape'].update(arc=360,radiusThickness=1,projectedCircle=projected_circle(assets,prefab,trans,objects,tid,shape,pose_model))
    else:
     if effective_rotation(tid)!={'x':0.,'y':0.,'z':0.,'w':1.} or float(e.required(shape,'radiusThickness'))!=1 or float(e.required(arc,'value'))!=360 or int(e.required(arc,'mode'))!=0 or float(e.required(arc,'spread'))!=0:raise ValueError('circle particle requires full static disk/identity/zero launch speed')
     record['shape'].update(arc=360,radiusThickness=1,nativePolicy='source Circle10 full stationary disk -> native CIRCLE; native radial RNG distribution')
  if 'SizeModule' in enabled:
   if e.required(size,'separateAxes')!='0':raise ValueError('separate size axes unsupported')
   record['sizeHermite']=scalar_curve(block(size,'curve'))
  if trail:
   record['sourceRendererMode']=5;record['sourceBuiltinMaterial']={'fileId':10308,'guid':'0000000000000000f000000000000000','pipelineDecoded':False};record['nativeBlend']='alpha';record['materialAdapter']='Explicit native flat-alpha Trail20, original builtin texture unavailable; no invented PNG'
  if record['rendererEnabled'] and not trail:
   if e.required(r,'m_RenderMode')!='0':raise ValueError('unsupported nonbillboard source particle renderer')
   if 'UVModule' not in enabled:
    mats=re.findall(r'fileID: (\d+), guid: ([0-9a-f]{32})',block(r,'m_Materials'))
    if len(mats)!=1:raise ValueError('ambiguous material texture particle')
    mat=resolve(mats[0][1]);mt=read(mat);texture=block(block(block(mt,'m_SavedProperties'),'m_TexEnvs'),'_MainTex')
    if e.vector(texture,'m_Scale')!={'x':1.,'y':1.} or e.vector(texture,'m_Offset')!={'x':0.,'y':0.}:raise ValueError('source material texture transform needs adapter')
    g=re.search(r'guid: ([0-9a-f]{32})',e.required(texture,'m_Texture'))[1];tex=resolve(g);used.add(tex);raw=tex.read_bytes()
    if raw[:8]!=b'\x89PNG\r\n\x1a\n':raise ValueError('source MainTex is not original PNG')
    import struct
    width,height=struct.unpack('>II',raw[16:24]);dest=output/'textures'/(g+'.png');dest.parent.mkdir(exist_ok=True);shutil.copyfile(tex,dest)
    record['sprite']={'sourceGuid':g,'sourceTexture':tex.relative_to(assets).as_posix(),'sourceTextureSha256':hashlib.sha256(raw).hexdigest(),'texture':dest.relative_to(output).as_posix(),'textureSha256':hashlib.sha256(raw).hexdigest(),'width':width,'height':height,'normalizationWidth':width,'frames':1,'sourcePivot':{'x':.5,'y':.5},'pixelProjection':'actual source MainTex, particle billboard centered normalised width'}
    record['spriteFrames']=[];record['uvPolicy']='source UVModule disabled: original material MainTex one full frame'
   else:
    if e.required(uv,'mode')!='1':raise ValueError('unsupported particle sprite-sheet mode')
    if e.required(uv,'flipU')!='0' or e.required(uv,'flipV')!='0':raise ValueError('particle UV flip requires adapter')
    refs=sprite_sequence(uv)
    record['serializedUVModule']=uv
    for g in refs:
     if g not in sprite_cache:
      source=resolve(g);sp=read(source);texg=re.search('guid: ([0-9a-f]{32})',e.required(sp,'texture'))[1];tex=resolve(texg);used.add(tex);png=tex.read_bytes();import struct;image_width,image_height=struct.unpack('>II',png[16:24])
      rect=block(sp,'textureRect');v={k:float(e.required(rect,k)) for k in ['x','y','width','height']}
      native_rect=dict(v)
      x,y=math.floor(v['x']+1e-4),math.floor(v['y']+1e-4);w,h=math.ceil(v['x']+v['width']-1e-4)-x,math.ceil(v['y']+v['height']-1e-4)-y
      logical=block(sp,'m_Rect')
      logical_width=float(e.required(logical,'width'));logical_height=float(e.required(logical,'height'));pivot=e.vector(sp,'m_Pivot');offset=e.vector(sp,'textureRectOffset')
      if min(logical_width,logical_height)<=0 or not all(0<=v<=1 for v in pivot.values()):raise ValueError('invalid source particle sprite canvas')
      dest=output/'textures'/(g+'.png');dest.parent.mkdir(exist_ok=True);crop_png(tex,dest,x,image_height-y-h,w,h)
      native_width,native_height=pad_sprite(dest,w,h,logical_width,logical_height,pivot,offset)
      sprite_cache[g]={'normalizationWidth':logical_width,'sourcePivot':pivot,'sourceTrimOffset':offset,'sourceLogicalSize':[logical_width,logical_height],'sourceGuid':g,'source':source.relative_to(assets).as_posix(),'sourceTexture':tex.relative_to(assets).as_posix(),'sourceTextureSha256':hashlib.sha256(tex.read_bytes()).hexdigest(),'texture':dest.relative_to(output).as_posix(),'textureSha256':hashlib.sha256(dest.read_bytes()).hexdigest(),'width':native_width,'height':native_height,'pixelsPerUnit':float(e.required(sp,'m_PixelsToUnits')),'sourceSprite':sp,'sourceTextureRect':native_rect,'nativePixelBounds':[x,y,w,h],'pixelQuantizationLimit':'conservative source-texel rectangle; <1px each edge; original source rectangle retained'}
    record['spriteFrames']=[sprite_cache[g] for g in refs]
    record['sprite']=dict(sprite_cache[refs[0]])
    if len(refs)>1:
     if float(e.required(uv,'cycles'))!=1 or range_value(uv,'startFrame') not in ([0.,.9999],[0.,0.],[0.,1.]):raise ValueError('unsupported source sprite sequence cycles/start')
     frame=scalar_curve(block(uv,'frameOverTime'))
     if len(frame)!=2 or abs(frame[0][1])>1e-6 or abs(frame[1][1]-.9999)>1e-6:raise ValueError('unsupported source frame-over-time curve')
     pack_frames(output,record['spriteFrames'],record['sprite'])
    record['sprite']['frames']=len(refs)
    # All source UV frames select the single exact sprite: timing is invariant.
    record['uvPolicy']='source single-sprite invariant' if len(refs)==1 else 'native lifetime animation of every source frame; source random start phase bounded to frame0'
   material_refs=re.findall(r'fileID: (\d+), guid: ([0-9a-f]{32})',block(r,'m_Materials'))
   if len(material_refs)!=1:raise ValueError('ambiguous source material')
   fid,mg=material_refs[0]
   if mg=='0000000000000000f000000000000000':
    if int(fid)==10308:record['materialAdapter']='Unity built-in Default-Particle10308 -> native alpha blend; HDR/soft intersection unavailable'
    elif int(fid)==10754:
     if scope_ids is None or 'UVModule' not in enabled or not record.get('spriteFrames'):raise ValueError('builtin10754 needs original decoded source sprite sequence')
     record['materialAdapter']='Explicit native-alpha compatibility projection of original UV sprites; builtin10754 shader pipeline/uniforms unavailable, not equivalent to10308 and not source blend parity'
     record['sourceBuiltinMaterial']={'fileId':10754,'guid':mg,'pipelineDecoded':False,'imageAuthority':'original enabled UVModule sprite sequence; every original texture/frame and source PS retained','nativeTintPolicy':'identity material projection; source particle initial color/alpha and lifetime gradients retained; original builtin uniforms unavailable'}
    else:raise ValueError('unsupported builtin material')
   else:
    mat=resolve(mg);mt=read(mat)
    shader=re.search(r'guid: ([0-9a-f]{32})',e.required(mt,'m_Shader'))[1]
    if shader=='0000000000000000f000000000000000':
     if int(re.search(r'fileID: (\d+)',e.required(mt,'m_Shader'))[1])!=10720:raise ValueError('unsupported builtin material shader')
     record['shaderSource']='UnityBuiltinParticle10720';record['shaderAdapter']='original material MainTex/color retained; native alpha billboard replaces builtin shader opaque/depth pipeline'
    elif shader=='9b96bf551cb095c48a0cf08916b3d634':
     shaderpath=resolve(shader);read(shaderpath);record['shaderSource']=shaderpath.relative_to(assets).as_posix();record['shaderSha256']=hashlib.sha256(shaderpath.read_bytes()).hexdigest()
    elif shader=='b4ffd20ff7792f447b3ba009dcb9a101':
     # 4.1 field water references the byte-identical admitted Sprite-Lit shader.
     expected={6000:'Resources/background/prefab/Pool.prefab',6001:'Resources/background/prefab/NightPool.prefab'}
     shaderpath=resolve(shader);shadertext=read(shaderpath)
     shaderhash=hashlib.sha256(shaderpath.read_bytes()).hexdigest()
     materialhash=hashlib.sha256(mt.replace(shader,'9b96bf551cb095c48a0cf08916b3d634').encode()).hexdigest()
     scoped_profile=None
     if scope_ids is None or prefab!=expected.get(source_id) or shaderhash!='39eb05c5d704c20d9fe845ed01d0206f0468477feaec635a06d3b705518a51cc' or materialhash!='15480e3bcd837b8129c6fa847fd8a3e1f93172dac09c3d39d5939476221a1236':
      if source_material_profile is None:raise ValueError('4.1 field Sprite-Lit exact source/material profile differs')
      scoped_profile=source41_material_profile(source_material_profile,assets,prefab,source_id,scope_ids,mat,mt,shader,shaderpath,factory_pose)
     record['shaderSource']=shaderpath.relative_to(assets).as_posix();record['shaderSha256']=shaderhash
     record['sourceShaderIdentityProof']=scoped_profile if scoped_profile is not None else {'oldGuid':'9b96bf551cb095c48a0cf08916b3d634','newGuid':shader,'sourceShaderBytesIdentical':True,'materialNormalizedShaderGuidSha256':materialhash,'sourceShaderTextIsDummy':'DummyShaderTextExporter' in shadertext,'policy':'existing native-alpha compatibility projection only; no compiled URP/shader parity claim'}
    elif shader=='0cc768990b7351a42bffa8216f48f775':
     shaderpath=resolve(shader);read(shaderpath)
     record['shaderSource']=shaderpath.relative_to(assets).as_posix();record['shaderSha256']=hashlib.sha256(shaderpath.read_bytes()).hexdigest()
     record['nativeMaterialCompatibility']=source41_material_profile(source_material_profile,assets,prefab,source_id,scope_ids,mat,mt,shader,shaderpath,factory_pose)
    elif shader=='bec799651b2ac204aa54e4b93aaa2d42':
     saved=block(mt,'m_SavedProperties');floats=block(saved,'m_Floats');colors=block(saved,'m_Colors');texture=block(block(saved,'m_TexEnvs'),'_MainTex')
     if float(e.required(floats,'_Brightness'))!=1 or float(e.required(floats,'_Transparent'))!=1 or colors.strip() not in ('','{}'):raise ValueError('Brightness native-alpha policy requires identity brightness/transparency/no material tint')
     if e.vector(texture,'m_Scale')!={'x':1.,'y':1.} or e.vector(texture,'m_Offset')!={'x':0.,'y':0.}:raise ValueError('Brightness material UV transform requires adapter')
     main_guid=re.search(r'guid: ([0-9a-f]{32})',e.required(texture,'m_Texture'))[1];main_texture=resolve(main_guid);main_bytes=main_texture.read_bytes();used.add(main_texture)
     if main_bytes[:8]!=b'\x89PNG\r\n\x1a\n':raise ValueError('Brightness requires real original source PNG')
     shaderpath=resolve(shader);shadertext=read(shaderpath);record['shaderSource']=shaderpath.relative_to(assets).as_posix();record['shaderSha256']=hashlib.sha256(shaderpath.read_bytes()).hexdigest()
     record['shaderAdapter']='Explicit native2D alpha projection: original source PS/UV imagery and identity material uniforms; compiled ShaderGraph blend/vertex pipeline unavailable, no URP shader parity'
     record['nativeMaterialCompatibility']={'brightness':1,'transparency':1,'materialTint':'no source color properties','mainTexture':main_texture.relative_to(assets).as_posix(),'mainTextureSha256':hashlib.sha256(main_bytes).hexdigest(),'sourceShaderTextIsDummy':'DummyShaderTextExporter' in shadertext,'sourceBlendProven':False,'policy':'approved native-alpha material projection; shader/HDR/soft-edge visual debt'}
    elif shader=='d260ed6423210714cb8a5c5952faa42a':
     shaderpath=resolve(shader);read(shaderpath)
     record['shaderSource']=shaderpath.relative_to(assets).as_posix();record['shaderSha256']=hashlib.sha256(shaderpath.read_bytes()).hexdigest()
     record['nativeMaterialCompatibility']=source41_miasma2_gray_profile(source_material_profile,assets,prefab,source_id,scope_ids,p,r,mat,mt,shader,shaderpath) if source_id==7201 else source41_ordinary7_gray_profile(source_material_profile,assets,prefab,source_id,scope_ids,p,r,mat,mt,shader,shaderpath,factory_pose)
     used.add(assets/record['nativeMaterialCompatibility']['mainTexture'])
    else:raise ValueError('unsupported source particle shader '+shader)
    record['materialSource']=mat.relative_to(assets).as_posix();record['materialSha256']=hashlib.sha256(mat.read_bytes()).hexdigest();record['serializedMaterial']=mt;record['materialAdapter']='source particle material -> native alpha blend; original RGB/alpha/sprite preserved; shader/HDR edge bounded'
    # Audited source glow policy, not an inferred Unity shader blend. These
    # source MainTex sprites contain opaque black RGB; alpha-over would cover
    # the lawn. Native additive keeps black at zero energy without editing any
    # image, source RGB/alpha gradient, module, timing or geometry.
    glow_sources={'Resources/plants/umbrellaleaf/laserumbrella/LaserUmbrellaPrefab.prefab':198632746491512912,
                  'Resources/plants/umbrellaleaf/laserumbrella/LightBall.prefab':198884547391421755}
    if scope_ids==[glow_sources.get(prefab)] and record['materialSource']=='Resources/shaders/sun/SunParticle.mat' and record['materialSha256']=='dece942b5c5fbb5a3cd4c309724b302885c25e79c523a7894aed7864ec7c0d87':
     if record.get('shaderSource')!='UnityBuiltinParticle10720' or record['sprite'].get('sourceTextureSha256')!='62fadea9d809b3e3857078c238560833da26bbdde4a0e3c1669734ed78c021ac':raise ValueError('audited native glow source shader/image differs')
     if any(v<0 for v in record['color'].values()) or any(v<0 for key in record['colorCurve'] for v in key[1:]):raise ValueError('audited glow requires nonnegative source color')
     record['nativeBlend']='additive'
     record['nativeBlendPolicy']={'scope':'audited LaserUmbrella/LightBall source glow only','sourceBlendProven':False,'serializedSrcBlend':1,'serializedDstBlend':0,'policy':'explicit nativeTod additive compatibility projection; builtin shader pipeline unavailable; not exact source blend/URP parity','sourceImageAndRGBAlphaTimingUnchanged':True}
  emitters.append(record)
 for p in sorted(used):sources.append({'path':p.relative_to(assets).as_posix(),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()})
 result={'schema':2,'sourceKind':source_id,'sourcePrefab':prefab,'sourcePrefabSha256':hashlib.sha256((assets/prefab).read_bytes()).hexdigest(),'bindingScope':'embeddedParticleComponents' if scope_ids is not None else 'sourceFactoryEffect','sourceComponentIds':scope_ids,'nativeAdapter':'TodParticleSystem source-compatible gradient/ranged-size/speed-curve subset','emitters':emitters,'birthPoints':[],'sources':sources,'ignoredBindings':[],'deferredComponents':[],'limits':['Native2D sphere/cone projection and random distribution differ from Unity3D','Native10ms quantization and stopAction child-tree shutdown not Unity runtime verified','Shader HDR/soft-particle material edge behavior bounded; native alpha blend','Every source sprite retained; random starting UV phase uses native frame0; native lifetime animation approximates Unity phase','Fractional UV crops conservatively quantized <1texel/edge; sequence canvases center-padded preserving original source pixels/PPU']}
 if root_groups:result['sourceSortingGroups']=root_groups;result['sourceComponentCoverage']={'completeParticleOnly':True,'particleCount':len(ps_owners),'rendererCount':len(render_owners),'onlyAdditionalComponent':210}
 if cherry_sort_proof is not None:emitters.sort(key=lambda record:cherry_sort_keys[record['sourceTransformFileId']]);result['sourceSortingGroups']=[cherry_sort_proof];result['sourceComponentCoverage']={'completeParticleOnly':True,'particleCount':3,'rendererCount':3,'onlyAdditionalComponent':210};result['limits'].append(cherry_sort_proof['runtimeBoundary'])
 if factory_identity_root:result['sourceFactoryRootPose']={'method':'CreateParticle.SetParticle','address':'0x180444630','rotation':'Quaternion.identity','prefabRotation':original_root_rotation,'scale':'prefab preserved'}
 if factory_pose is not None:result['sourceFactoryRootPose']={**factory_pose,'prefabRotation':original_root_rotation,'scale':'prefab preserved'}
 (output/'effect.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');return result

if __name__=='__main__':
 import argparse
 p=argparse.ArgumentParser();p.add_argument('assets');p.add_argument('prefab');p.add_argument('output');p.add_argument('--source-id',type=int,required=True);p.add_argument('--factory-identity-root',action='store_true',help='only for source CreateParticle.SetParticle444630, which overwrites the root rotation');p.add_argument('--source-material-profile');p.add_argument('--source-factory-pose-proof');a=p.parse_args();q=export(pathlib.Path(a.assets),a.prefab,pathlib.Path(a.output),a.source_id,factory_identity_root=a.factory_identity_root,source_material_profile=a.source_material_profile,source_factory_pose_proof=a.source_factory_pose_proof);print('Source effect',q['sourceKind'],'strict native-subset emitters',len(q['emitters']),'birthPoints',len(q['birthPoints']))
