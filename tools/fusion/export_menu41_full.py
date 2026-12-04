"""Export Fusion 4.1 UI Images, RectTransforms and finite source navigation.

No Unity player is required. Sprites and animation keys remain source assets;
unsupported menu game modes are retained as unavailable entries.
"""
import argparse, hashlib, json, math, re, sys
from pathlib import Path
import export_animation as unity
from PIL import Image

MENUS = ('MainMenu', 'MainMenu_travel', 'ChallengeMenu', 'HotLevelMenu',
         'AdvantureMenu', 'AdvantureMenu2', 'NightSnowAdvantureMenu')

def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()
def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, ensure_ascii=False, indent=2, allow_nan=False)+'\n', encoding='utf-8', newline='\n')
def localref(body, key):
    value=unity.field(body,key,''); m=re.search(r'fileID: (-?\d+)',value)
    return int(m[1]) if m else 0
def guid(body, key):
    m=re.search(r'guid: ([0-9a-f]{32})',unity.field(body,key,''))
    return m[1] if m else ''
def values(body, key, axes, default):
    value=unity.field(body,key,'')
    found={k:float(v) for k,v in re.findall(r'([xyzwrgba]): ([-+\d.eE]+)',value)}
    return [found.get(k,default[i]) for i,k in enumerate(axes)]
def text(body, key='m_text'):
    value=unity.field(body,key,'')
    return unity.yaml_string(value) if value else ''
def translate(value):
    exact={'Challenge Mode':'Испытания','Recommended Levels':'Рекомендуемые уровни',
      'Back to Menu':'Назад в меню','Main Story':'Основной сюжет','Side Story':'Побочные уровни',
      'Task Rewards':'Награды за задания','Star Upgrades':'Звёздные улучшения',
      'Starbound Challenges':'Звёздные испытания','Switch Difficulty':'Сменить сложность',
      'Next Chapter':'Следующая глава','Previous Chapter':'Предыдущая глава',
      'Adventure: Classic':'Классическое\nприключение','Fusion Challenge':'Испытания\nслияния',
      'Ten-Flag\nChallenge':'Испытание\nдесяти флагов','Mini Games':'Мини-игры',
      'Vasebreaker':'Вазобой','Adventure: Extra':'Дополнительные\nуровни',
      'Starbound Adventure\nSnow Update':'Звёздные уровни\nСнежное обновление',
      'Super Custom\nLevels':'Пользовательские\nуровни','Incomplete':'Не завершено',
      'Adventure Extra:\nMemory: Snowy Night':'Дополнительное приключение:\nСнежная ночь',
      'Enter Snowy Night from\nRecommended Levels':'Снежная ночь —\nв рекомендуемых уровнях',
      'Coming Soon':'Скоро','Fusion Showcase':'Показ слияний','Current Version':'Текущая версия'}
    exact.update({'Settings':'Настройки','Changelog':'Список изменений',
      'Classic Tower:\nDefense Mode':'Классическая\nоборона башни',
      'The Gods: Evolved':'Боги: эволюция','The Gods: Evolved\nPurgatory':'Боги: эволюция\nЧистилище',
      'Odyssey: Evolved':'Одиссея: эволюция','Plant Tycoon':'Растительный магнат','Magic Brush':'Волшебная кисть',
      'ZombiesTD Classic 1':'Классическая защита зомби 1','ZombiesTD Classic 2':'Классическая защита зомби 2',
      'Odyssey Gacha:\nScratch Off!':'Лотерея Одиссеи:\nСотри и выиграй!',
      'The game will always be free————click here to follow the author LanPiaoPiaoFly!':'Игра всегда будет бесплатной — автор LanPiaoPiaoFly',
      'Click here to follow artist: Fish Toast':'Художник: Fish Toast'})
    exact.update({
      'Explode-o-shooter\nChallenge':'Испытание\nВзрывострела',
      'Chompzilla\nChallenge':'Испытание\nСуперзубастика',
      'Charm-shroom\nChallenge':'Испытание\nСупергипногриба',
      'Glacier-shroom\nChallenge':'Испытание\nСупердымогриба',
      'Infernowood\nChallenge':'Испытание\nСуперогнепня',
      'Hydra Kelp\nChallenge':'Испытание\nСуперводоросли',
      'Stardrop\nChallenge':'Испытание\nМетеорной звезды',
      'Pumpkarrier\nChallenge':'Испытание\nСупертыквы',
      'Salad-pult\nChallenge':'Испытание\nСуперпульты',
      'Alchemist Umbrella\nChallenge':'Испытание\nСуперзонтолиста',
      'Spruce Supershooter\nChallenge':'Испытание\nЕли-суперстрела',
      'Jicamagic\nChallenge':'Испытание\nКатализатора',
      'Ten-Flag Challenge:\nDay':'Десять флагов:\nДень',
      'Ten-Flag Challenge:\nZomBotany':'Десять флагов:\nЗомботаника',
      'Ten-Flag Challenge:\nRandom Plants':'Десять флагов:\nСлучайные растения',
      'Ten-Flag Challenge:\nRandom Zombies':'Десять флагов:\nСлучайные зомби',
      'Ten-Flag Challenge:\nRandomized Teams':'Десять флагов:\nСлучайные команды',
      'Ten-Flag Challenge:\nNight':'Десять флагов:\nНочь',
      "Ten-Flag Challenge:\nScaredy's Dream":'Десять флагов:\nСон Трусогриба',
      'Ten-Flag Challenge:\nNight Dance':'Десять флагов:\nНочной танец',
      'Ten-Flag Challenge:\nPool':'Десять флагов:\nБассейн',
      'Ten-Flag Challenge:\nFog':'Десять флагов:\nТуман',
      'Ten-Flag Challenge:\nEquivalent Exchange':'Десять флагов:\nРавноценный обмен',
      'Ten-Flag Challenge:\nRoof':'Десять флагов:\nКрыша',
      "Scaredy's Dream":'Сон Трусогриба',
      'Pole Vaulting\nDisco':'Дискотека\nпрыгунов с шестом',
      'Compact\nPlanting':'Плотная\nпосадка',
      'Newspaper\nWar':'Газетная\nвойна',
      'Z-Day':'День зомби',
      'Matryoshka':'Матрёшка',
      "Columns Like\nYou See 'Em":'Колонны\nкак на подбор',
      "It's Raining\nSeeds":'Дождь\nиз семян',
      'Last Stand':'Последний рубеж',
      'Air Raid':'Воздушный налёт',
      'Advanced Challenge\n12-Lane Day':'Сложное испытание:\nДень, 12 рядов',
      'Advanced Challenge\n12-Lane Pool':'Сложное испытание:\nБассейн, 12 рядов',
      "Mirrors Like\nYou See 'Em":'Зеркала\nкак на подбор',
      'True Art is\nan Explosion!':'Искусство —\nэто взрыв!',
      'Pogo Party!':'Вечеринка прыгунов!',
      'Attack on\nGargantuar!':'Атака\nГаргантюа!',
      'Sort-a-Zombie':'Сортировка зомби',
      'Explode-O-su!':'Взрывной ритм!',
      'Zum-nut!':'Зум-орех!',
      'Squash Showdown!':'Поединок Кабачков!',
      'Hypno-nut':'Гипноорех',
      "Dr. Zomboss'\nRevenge":'Месть\nдоктора Зомбосса',
      'Protect the\nGold Magnet':'Защити\nЗолотой магнит',
      'Compact Planting 2':'Плотная посадка 2',
      'Bungee Blitz':'Налёт тарзанок',
      'Beghouled':'Зомби-самоцветы',
      'Seeing Stars':'Звёздный узор',
      'Wall-nut Billiards':'Ореховый бильярд',
      'Wall-nut Billiards 2':'Ореховый бильярд 2',
      'Wall-nut Billiards 3':'Ореховый бильярд 3',
      'Whack a Zombie':'Ударь зомби',
      'Zombie Nimble\nZombie Quick':'Ловкий зомби,\nбыстрый зомби',
      'High Gravity':'Высокая гравитация',
      'Chomper Snake':'Змейка Челюстника',
      'Chinese Chezz':'Китайские шахматы',
      'Squash Showdown! 2':'Поединок Кабачков! 2',
      'Zombies vs Zombies':'Зомби против зомби',
      'Pond':'Пруд',
      'Melon Ninja':'Арбузный ниндзя',
      'Eclipse':'Затмение',
      'Wall-nut Bowling':'Ореховый боулинг',
      "Iceborg Executrix's\nRevenge":'Месть\nЛедяной правительницы',
      'Big Trouble\nLittle Zombie':'Большие проблемы,\nмаленькие зомби',
      'True Art is an\nExplosion! 2':'Искусство —\nэто взрыв! 2',
      'Capture the Flag':'Захват флага',
      'Attack on\nGargantuar! 2':'Атака\nГаргантюа! 2',
      'Grave Breaker':'Разрушитель могил',
      'Grave Breaker:\nEndless':'Разрушитель могил:\nБесконечность',
      'Grave Breaker 2':'Разрушитель могил 2',
      'Volcanic Beach':'Вулканический пляж',
      'Art Challenge:\nWall-nut':'Художественное испытание:\nСтеноорех',
      'I, Zombie':'Я, зомби',
      "Archduke's Revenge":'Месть Эрцгерцога',
      'Beghouled 2:\nBotany Crush':'Зомби-самоцветы 2:\nРастительная мозаика',
      'Nut-o-mite':'Орехомит',
      'Lava':'Лава',
      'Minesweeper':'Сапёр',
      'I, Zomboss?':'Я, Зомбосс?',
      'Fusion Challenge:\nWheelbarrow':'Испытание слияния:\nТачка',
      'Time Attack':'Игра на время',
      'Someday':'Когда-нибудь',
      'Vasebreaker 2':'Вазобой 2',
      'Chain Reaction':'Цепная реакция',
      'Vasebreaker PVP':'Вазобой PvP',
      'The Vase Less\nTravelled by':'Неизведанные\nвазы',
      'Absolute Firepower':'Абсолютная огневая мощь',
      'Potluck':'Сюрприз в горшке',
      '0: Easy Mode':'0: Лёгкий режим',
      'Difficulty: 12':'Сложность: 12',
      'Odyssey Gacha':'Лотерея Одиссеи',
      'Gargantuar\nTsunami':'Цунами\nГаргантюа',
      'Can You Dig It?':'Сможешь выкопать?',
      "You Can't Dig It":'Не выкопаешь',
      "Don't Trample\nthe Flowers":'Не топчи\nцветы',
      'Random Challenge':'Случайное испытание',
      'Starbound Plant:\nGatling Cherrybomber':'Звёздное растение:\nВишнёвый гатлинг-бомбардир',
      'Starbound Plant:\nCherrizilla':'Звёздное растение:\nВишнезилла',
      'Super Odyssey\nGacha':'Суперлотерея\nОдиссеи',
      'Starbound Plant:\nDoominator':'Звёздное растение:\nДоминатор',
      'Starbound Plant:\nMagnetar':'Звёздное растение:\nМагнетар',
      'Starbound Plant:\nShroomageddon':'Звёздное растение:\nАрмагриб',
      'Starbound Plant:\nWither-pult':'Звёздное растение:\nИссушающий арбузомёт',
      'Starbound Pool\n(Endless)':'Звёздный бассейн\n(Бесконечность)',
      'Difficulty Level: 10\n(Click for Info)':'Сложность: 10\n(Нажмите для справки)',
      'Increase Difficulty':'Увеличить сложность',
      'Decrease Difficulty':'Уменьшить сложность',
      'Evolve Plants':'Улучшить растения'})
    clean=re.sub(r'<[^>]+>','',value).strip()
    if clean in exact:return exact[clean]
    clean=re.sub(r'^Snow: Level (\d+)$',r'Снег: уровень \1',clean)
    clean=re.sub(r'^Level (\d+)$',r'Уровень \1',clean)
    clean=re.sub(r'^Side Story (\d+)$',r'Побочный уровень \1',clean)
    clean=re.sub(r'^Starlight: ', 'Звёздный свет: ',clean)
    for en,ru in [('Day','День'),('Night','Ночь'),('Pool','Бассейн'),('Night Pool','Ночной бассейн'),('Roof','Крыша'),('Snow','Снег')]:
        clean=clean.replace('Звёздный свет: '+en,'Звёздный свет: '+ru)
    return clean

def export(assets, index, output):
    assets=assets.resolve(); output=output.resolve()
    if output==assets or assets in output.parents:raise ValueError('output inside source assets')
    output.mkdir(parents=True,exist_ok=True)
    source={}; sprites={}; menus={}; deferred=[]
    def resolve(g):
        if g not in index:raise ValueError('unknown source GUID '+g)
        return assets/index[g]
    def sprite(g):
        if not g:return ''
        filename='sprite-'+g+'.png'
        if filename in sprites:return filename
        p=resolve(g);b=p.read_text(encoding='utf-8-sig')
        if not re.search(r'^--- !u!213 ',b,re.M):raise ValueError('non-Sprite reference '+str(p))
        texture=resolve(guid(b,'texture'))
        block=re.search(r'^    textureRect:\n(.*?)(?=^    \w)',b,re.M|re.S)
        rect={k:float(re.search(r'^      '+k+r': (.*)',block[1],re.M)[1]) for k in ('x','y','width','height')}
        if int(unity.field(b,'settingsRaw','64')) not in (0,64):raise ValueError('rotated packed sprite '+str(p))
        with Image.open(texture) as picture:
            box=tuple(round(v) for v in (rect['x'],picture.height-rect['y']-rect['height'],rect['x']+rect['width'],picture.height-rect['y']))
            picture.convert('RGBA').crop(box).save(output/filename)
        border=values(b,'m_Border','xyzw',[0,0,0,0])
        sprites[filename]={'sourceGuid':g,'source':p.relative_to(assets).as_posix(),'texture':texture.relative_to(assets).as_posix(),
          'border':border,'pixelsPerUnit':float(unity.field(b,'m_PixelsToUnits','100')),'sha256':sha(output/filename)}
        source[p.relative_to(assets).as_posix()]=sha(p);source[texture.relative_to(assets).as_posix()]=sha(texture)
        return filename
    for name in MENUS:
        p=assets/'Resources/ui/prefabs'/(name+'.prefab');source[p.relative_to(assets).as_posix()]=sha(p)
        docs={i:(t,b) for t,i,b in unity.documents(p.read_text(encoding='utf-8-sig'))}
        objects={i:b for i,(t,b) in docs.items() if t==1}
        rects={i:b for i,(t,b) in docs.items() if t==224}
        componentGo={i:localref(b,'m_GameObject') for i,(t,b) in docs.items()}
        goRect={localref(b,'m_GameObject'):i for i,b in rects.items()}
        nodes=[]; lookup={}; paths={}
        def visit(i,parent):
            b=rects[i];go=localref(b,'m_GameObject');ob=objects[go];n=len(nodes)
            nodeName=unity.field(ob,'m_Name');path=(nodes[parent]['path']+'/' if parent>=0 else '')+nodeName
            rot=values(b,'m_LocalRotation','xyzw',[0,0,0,1])
            if any(abs(v)>1e-5 for v in rot[:3]):raise ValueError('rotated RectTransform '+path)
            node={'name':nodeName,'path':path,'parent':parent,'active':unity.field(ob,'m_IsActive')=='1',
              'anchorMin':values(b,'m_AnchorMin','xy',[.5,.5]),'anchorMax':values(b,'m_AnchorMax','xy',[.5,.5]),
              'position':values(b,'m_AnchoredPosition','xy',[0,0]),'size':values(b,'m_SizeDelta','xy',[0,0]),
              'pivot':values(b,'m_Pivot','xy',[.5,.5]),'scale':values(b,'m_LocalScale','xy',[1,1]),'graphics':[]}
            nodes.append(node);lookup[go]=n;paths[i]=n
            for child in re.findall(r'fileID: (\d+)',unity.section(b,'m_Children')):
                if int(child) in rects:visit(int(child),n)
        visit(next(i for i,b in rects.items() if localref(b,'m_Father')==0),-1)
        def nodeForRef(b,f):
            ident=localref(b,f)
            if ident in paths:return paths[ident]
            if ident in lookup:return lookup[ident]
            return lookup.get(componentGo.get(ident,0),-1)
        images={}
        hiddenMasks={componentGo[i] for i,(t,b) in docs.items() if t==114 and unity.field(b,'m_ShowMaskGraphic')=='0'}
        for i,(t,b) in docs.items():
            go=componentGo.get(i,0)
            if t!=114 or go not in lookup:continue
            n=lookup[go];node=nodes[n]
            if unity.field(b,'m_Sprite') is not None:
                typ=int(unity.field(b,'m_Type','0'))
                if typ not in (0,1):raise ValueError('unsupported UI Image type '+str(typ))
                g=guid(b,'m_Sprite')
                if g=='0000000000000000f000000000000000' and go in hiddenMasks and localref(b,'m_Sprite')==10917:
                    node['clip']=True;node['sourceHiddenMaskSprite']=10917
                    continue
                graphic={'image':sprite(g),'type':typ,'color':values(b,'m_Color','rgba',[1,1,1,1]),
                   'enabled':unity.field(b,'m_Enabled','1')=='1','ppuMultiplier':float(unity.field(b,'m_PixelsPerUnitMultiplier','1')),
                   'preserveAspect':unity.field(b,'m_PreserveAspect','0')=='1','solid':not g and localref(b,'m_Sprite')==0}
                images[i]=(n,len(node['graphics']));node['graphics'].append(graphic)
            if unity.field(b,'m_text') is not None:
                en=re.sub(r'<[^>]+>','',text(b)).strip()
                node['graphics'].append({'textEn':en,'textRu':translate(text(b)),
                 'fontSize':float(unity.field(b,'m_fontSize','32')),'color':values(b,'m_fontColor','rgba',[1,1,1,1]),
                 'alignment':int(unity.field(b,'m_HorizontalAlignment','2')),'enabled':unity.field(b,'m_Enabled','1')=='1'})
            if unity.field(b,'m_Softness') is not None or unity.field(b,'m_ShowMaskGraphic') is not None:node['clip']=True
        for i,(t,b) in docs.items():
            go=componentGo.get(i,0)
            if t!=114 or go not in lookup:continue
            n=lookup[go];node=nodes[n];script=index.get(guid(b,'m_Script'),'');kind=Path(script).stem
            action=None
            if kind=='MainMenu':
                for fld in ('TravelEnter','MystriousEnter','RecipeEnter','GardenEnter','hotLevelEnter'):
                    target=nodeForRef(b,fld)
                    if target>=0:nodes[target]['visibleAfterCompleted0']=45
                for fld,level in (('challengeLevel',9),('izLevel',18),('survivalLevel',27)):
                    target=nodeForRef(b,fld)
                    if target>=0:nodes[target]['unlockCompleted0']=level
            if kind=='AdvantureLevelText':node['dynamic']='adventureChapter' if unity.field(b,'big','0')=='1' else 'adventureLevel'
            if kind=='OpenUrl':action={'kind':'url','url':text(b,'url')}
            if kind=='FirstBtns':action={'kind':'group','show':nodeForRef(b,'pageToOpen'),'hide':nodeForRef(b,'firstBtns')}
            elif kind=='BackToIndex':action={'kind':'group','show':nodeForRef(b,'firstBtns'),'hide':node['parent']}
            elif kind=='PageBtn':action={'kind':'page','group':nodeForRef(b,'clgLevel'),'delta':1 if unity.field(b,'next','0')=='1' else -1,'max':int(unity.field(b,'maxPage','1'))}
            elif kind=='StarAdvantureLevelButton':action={'kind':'play','mode':10,'level':int(unity.field(b,'level','0'))}
            elif kind=='Advanture_Btn':
                mode=int(unity.field(b,'levelType','-1'));level=int(unity.field(b,'buttonNumber','0'))
                if level==-1:action={'kind':'back','main':True}
                elif level in (-2,-3):action={'kind':'page','group':nodeForRef(b,'levelCtrl'),'delta':1 if level==-2 else -1,'max':2}
                else:action={'kind':'play' if mode in (0,8,10) and level>0 else 'held','mode':mode,'level':level}
            elif kind=='TheButton' and name=='NightSnowAdvantureMenu' and re.search(r'/Level_\d+$',node['path']):
                visible=int(node['name'].split('_')[-1]);action={'kind':'play' if visible<=9 else 'held','mode':8,'level':visible+9}
                for graphic in node['graphics']:
                    if 'textEn' in graphic:graphic['textEn']='Level '+str(visible);graphic['textRu']='Уровень '+str(visible)
            calls=re.findall(r'^\s+m_MethodName:([^\r\n]*)',b,re.M)
            if calls and not action:
                method=calls[0].strip();arg=re.search(r'^\s+m_StringArgument:([^\r\n]*)',b,re.M);arg=arg[1].strip() if arg else ''
                if method in ('PopMenu','BackToMainMenu'):action={'kind':'back','main':method=='BackToMainMenu'}
                elif method in ('NextScene','LastScene'):action={'kind':'chapter','delta':1 if method=='NextScene' else -1}
                elif method=='EnterClassicAdvanture':action={'kind':'adventure'}
                elif method=='EnterChallengeMenu':action={'kind':'menu','menu':'ChallengeMenu'}
                elif method in ('PushMenuUp','EnterNormalMenu') and arg in MENUS:action={'kind':'menu','menu':arg}
                elif method=='SwitchTravelMode':action={'kind':'menu','menu':'MainMenu' if name=='MainMenu_travel' else 'MainMenu_travel'}
                elif method=='PushMenuUp' and arg in ('AlmanacMenu','PlayerSaveMenu','PauseMenu_mainMenu','OptionMenu'):
                    action={'kind':'native','native':{'AlmanacMenu':'almanac','PlayerSaveMenu':'profile','PauseMenu_mainMenu':'options','OptionMenu':'options'}[arg]}
                elif method=='ExitGame':action={'kind':'native','native':'quit'}
                else:action={'kind':'held','sourceMethod':method,'sourceArgument':arg}
            if action:
                action['sourceScript']=script;action['sourceComponent']=i
                control=nodeForRef(b,'rectTransform')
                if control<0:control=n
                action['hitNode']=control;node['action']=action
                highlight=guid(b,'highLightSprite')
                target=images.get(localref(b,'image'))
                targetNode,targetGraphic=target if target else (control,0)
                if highlight and nodes[targetNode]['graphics'] and 'image' in nodes[targetNode]['graphics'][targetGraphic]:
                    nodes[targetNode]['graphics'][targetGraphic]['hover']=sprite(highlight)
                    nodes[targetNode]['graphics'][targetGraphic]['control']=n
        # Source InitLevels binds the actual first nine buttons dynamically.
        if name=='NightSnowAdvantureMenu':
            for node in nodes:
                match=re.search(r'/Level_(\d+)/',node['path'])
                if match:
                    number=int(match[1])
                    for graphic in node['graphics']:
                        if 'textEn' in graphic and node['name'] not in ('Lock','Locked'):
                            graphic['textEn']='Level '+str(number) if number<=9 else 'Coming Soon'
                            graphic['textRu']='Уровень '+str(number) if number<=9 else 'Скоро'
        menus[name]={'nodes':nodes}
    clips={}
    for name in ('Enter','idle','water','cloud'):
        p=assets/'Resources/ui/mainmenu'/(name+'.anim');s=p.read_text(encoding='utf-8-sig');source[p.relative_to(assets).as_posix()]=sha(p);curves=[]
        for block in re.split(r'\n  - (?:serializedVersion: 2\n    )?curve:\n',unity.section(s,'m_FloatCurves'))[1:]:
            attr=unity.required(block,'attribute');path=unity.yaml_string(unity.required(block,'path'))
            if int(unity.required(block,'classID'))!=224 or attr not in ('m_AnchoredPosition.x','m_AnchoredPosition.y'):raise ValueError('unexpected main-menu curve')
            keyBlock=re.search(r'm_Curve:(.*?)(?=\n +m_PreInfinity:)',block,re.S)[1];keys=[]
            for key in re.split(r'\n\s+- serializedVersion: 3\n',keyBlock)[1:]:
                if int(unity.required(key,'weightedMode'))!=0:raise ValueError('weighted menu curve')
                values41=[float(unity.required(key,x)) for x in ('time','value','inSlope','outSlope')]
                if any(math.isnan(v) for v in values41):raise ValueError('NaN UI animation key')
                keys.append([v if math.isfinite(v) else ('Infinity' if v>0 else '-Infinity') for v in values41])
            curves.append({'path':'MainMenu/'+path,'axis':0 if attr.endswith('.x') else 1,'keys':keys})
            if path.startswith('path_0x'):deferred.append({'clip':name,'path':path,'reason':'exact source orphan binding; no matching hierarchy target','keys':keys})
        clips[name]={'length':float(re.search(r'm_StopTime: ([^\r\n]*)',s)[1]),'curves':curves}
    write(output/'source41-menu.json',{'schema':2,'sourceVersion':'4.1','canvas':[1920,1080],
      'canvasScreenMatchMode':1,'menus':menus,'sprites':sprites,'mainAnimations':clips,
      'deferredBindings':deferred,'sources':source})
    print(json.dumps({'menus':len(menus),'nodes':sum(len(v['nodes']) for v in menus.values()),'sprites':len(sprites),'sources':len(source),'deferredBindings':len(deferred)}))

if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('--assets',type=Path,required=True);ap.add_argument('--guid-index',type=Path,required=True);ap.add_argument('--output',type=Path,required=True)
    args=ap.parse_args();export(args.assets,json.loads(args.guid_index.read_text(encoding='utf-8-sig'))['index'],args.output)
