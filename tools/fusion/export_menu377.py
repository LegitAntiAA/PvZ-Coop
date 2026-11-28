"""Convert authored MainMenuFHD/FHD2 RectTransform/Image art for the native selector.

Requires Pillow. No game assets are synthesized. Native input/widgets are bound by
semantic source node name; source UI coordinates are retained at 1920x1080.
"""
import argparse,hashlib,json,math,re,sys
from pathlib import Path
from PIL import Image,ImageDraw
import export_animation as unity

BUTTONS={'Advanture':'adventure','Games':'minigame','Riddle':'puzzle','Survival':'survival',
         'Shop':'store','Almanac':'almanac','Garden':'zen','Options':'options','Help':'help',
         'Exit':'quit','Setname':'profile'}
PASSIVE={'Sky_1','Sky_2','House_1','Tree_1','Grave_1','Nameboard','Nameboard2',
         'Flower1','Flower2','Flower3','leave0','leave1','leave2','leave3','leave4','leave5','Logo'}

def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def dump(path,data):path.write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
def tinted(image,color):
    return Image.merge('RGBA',tuple(channel.point(lambda value,factor=factor:round(value*factor)) for channel,factor in zip(image.split(),color)))
def guid(text,field):
    value=unity.field(text,field,'');m=re.search(r'guid: ([0-9a-f]{32})',value)
    return m[1] if m else None

def export(assets,output):
    assets=assets.resolve();output=output.resolve()
    if output==assets or assets in output.parents:raise ValueError('Output cannot be inside original source assets')
    output.mkdir(parents=True,exist_ok=True)
    # These menus reference the existing source UI sprites, not arbitrary prefabs.
    index={}
    for p in (assets/'Resources/ui/spirte').rglob('*.meta'):
        m=re.search(r'^guid: ([0-9a-f]{32})',p.read_text(encoding='utf-8'),re.M)
        if m:index[m[1]]=Path(str(p)[:-5])
    sprites={};sources={};tiles=[]
    def sprite(g):
        if g in sprites:return sprites[g]
        path=index[g];text=path.read_text(encoding='utf-8');texture=index[guid(text,'texture')]
        image=Image.open(texture).convert('RGBA')
        rectBlock=re.search(r'^    textureRect:\n(.*?)(?=^    \w)',text,re.M|re.S)[1]
        rect={key:float(re.search(r'^      '+key+r': ([^\n]+)',rectBlock,re.M)[1]) for key in ['x','y','width','height']}
        if int(unity.field(text,'settingsRaw','64'))!=64:raise ValueError('Unsupported packed sprite rotation: '+path.name)
        box=(rect['x'],image.height-rect['y']-rect['height'],rect['x']+rect['width'],image.height-rect['y'])
        result=image.crop(tuple(round(x) for x in box))
        name='sprite-'+g+'.png';result.save(output/name)
        sources[path.relative_to(assets).as_posix()]=sha(path);sources[texture.relative_to(assets).as_posix()]=sha(texture)
        sprites[g]=(name,result)
        tiles.append((path.stem,result.copy()))
        return sprites[g]
    manifest={'schema':1,'sourceViewport':[1920,1080],'defaultVariant':'MainMenuFHD',
        'variantSelection':'Authored FHD variant; active original runtime FHD/FHD2 selection is not established.',
        'variants':{},'sources':sources}
    for variant,canvasWidth in [(v,w) for v in ['MainMenuFHD','MainMenuFHD2'] for w in [1920,1440]]:
        sceneName=variant+('-4x3' if canvasWidth==1440 else '')
        prefab=assets/'Resources/ui/mainmenu'/(variant+'.prefab');text=prefab.read_text(encoding='utf-8')
        docs={i:(kind,body) for kind,i,body in unity.documents(text)}
        objects={i:{'name':unity.field(b,'m_Name'),'active':unity.field(b,'m_IsActive')=='1'} for i,(k,b) in docs.items() if k==1}
        rects={i:b for i,(k,b) in docs.items() if k==224};images={}
        for _,(kind,body) in docs.items():
            if kind==114 and unity.field(body,'m_Sprite') is not None:images[unity.reference(body,'m_GameObject')]=body
        states={};nodes=[]
        def layout(i):
            if i in states:return states[i]
            b=rects[i];p=unity.reference(b,'m_Father');pivot=unity.vector(b,'m_Pivot')
            parent=layout(p) if p else {'size':[canvasWidth,1080],'pivot':[.5,.5],'position':[canvasWidth/2,540],'scale':[1,1],'active':True}
            amin=unity.vector(b,'m_AnchorMin');amax=unity.vector(b,'m_AnchorMax');pos=unity.vector(b,'m_AnchoredPosition')
            delta=unity.vector(b,'m_SizeDelta');scale=unity.vector(b,'m_LocalScale');rotation=unity.vector(b,'m_LocalRotation')
            if abs(rotation['z'])>1e-5 or abs(rotation['x'])>1e-5 or abs(rotation['y'])>1e-5:raise ValueError('Rotated UI node unsupported')
            game=objects[unity.reference(b,'m_GameObject')]
            size=[parent['size'][j]*(amax[k]-amin[k])+delta[k] for j,k in enumerate(['x','y'])]
            point=[parent['position'][j]+parent['scale'][j]*(parent['size'][j]*(amin[k]+(amax[k]-amin[k])*pivot[k]-parent['pivot'][j])+pos[k]) for j,k in enumerate(['x','y'])]
            totalScale=[parent['scale'][j]*scale[k] for j,k in enumerate(['x','y'])]
            bounds=[point[0]-pivot['x']*size[0]*totalScale[0],1080-point[1]-(1-pivot['y'])*size[1]*totalScale[1],size[0]*totalScale[0],size[1]*totalScale[1]]
            result={'size':size,'pivot':[pivot['x'],pivot['y']],'position':point,'scale':totalScale,'active':parent['active'] and game['active'],'bounds':bounds}
            states[i]=result;return result
        def visit(i):
            b=rects[i];gameId=unity.reference(b,'m_GameObject');game=objects[gameId];state=layout(i)
            image=images.get(gameId);name=game['name']
            if image and state['active'] and unity.field(image,'m_Enabled')=='1' and name in PASSIVE|BUTTONS.keys():
                g=guid(image,'m_Sprite')
                if g:
                    if unity.field(image,'m_Type')!='0' or unity.field(image,'m_UseSpriteMesh')!='0':raise ValueError('Unsupported source Image mode: '+name)
                    filename,_=sprite(g)
                    tint=unity.vector(image,'m_Color')
                    nodes.append({'sourceNode':name,'rect':state['bounds'],'image':filename,'color':[tint[k] for k in ['r','g','b','a']],'button':BUTTONS.get(name)})
            children=unity.section(b,'m_Children')
            for child in re.findall(r'fileID: (\d+)',children):visit(int(child))
        root=next(i for i,b in rects.items() if unity.reference(b,'m_Father')==0);visit(root)
        canvas=Image.new('RGBA',(canvasWidth,1080),(0,0,0,0));buttons=[]
        for node in nodes:
            picture=tinted(Image.open(output/node['image']).convert('RGBA'),node['color']);x,y,w,h=node['rect']
            if node['button']:buttons.append(node);continue
            picture=picture.resize((max(1,round(w)),max(1,round(h))),Image.Resampling.BICUBIC)
            canvas.alpha_composite(picture,(round(x),round(y)))
        # A source sky Image must cover the viewport. Fail instead of adding art.
        if canvas.getchannel('A').getextrema()[0]!=255:raise ValueError('Source background has uncovered pixels: '+variant)
        background=sceneName+'-background.png';canvas.save(output/background)
        preview=canvas.copy()
        for node in buttons:
            x,y,w,h=node['rect'];p=tinted(Image.open(output/node['image']).convert('RGBA'),node['color']).resize((round(w),round(h)),Image.Resampling.BICUBIC)
            preview.alpha_composite(p,(round(x),round(y)))
        preview.resize((800 if canvasWidth==1440 else 1066,600),Image.Resampling.LANCZOS).save(output/(sceneName+'-preview.png'))
        player=next(layout(i)['bounds'] for i,b in rects.items() if objects[unity.reference(b,'m_GameObject')]['name']=='Playername')
        manifest['variants'][sceneName]={'sourcePrefab':prefab.relative_to(assets).as_posix(),'sourceViewport':[canvasWidth,1080],'background':background,'buttons':buttons,'playerNameRect':player,'staticSourcePose':True}
        sources[prefab.relative_to(assets).as_posix()]=sha(prefab)
    sheet=Image.new('RGB',(800,math.ceil(len(tiles)/5)*145),(40,44,39));draw=ImageDraw.Draw(sheet)
    for i,(name,picture) in enumerate(tiles):
        picture.thumbnail((150,115));x=(i%5)*160;y=(i//5)*145
        sheet.paste(picture,(x,y),picture);draw.text((x+3,y+119),name[:24],fill=(245,245,235))
    sheet.save(output/'source-contact-sheet.png')
    dump(output/'menu.json',manifest)
    print('Converted two authored source variants;',len(sprites),'source sprite crops;',len(sources),'provenance hashes. No runtime verification.')

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--assets',type=Path,required=True);parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args();export(args.assets,args.output)
