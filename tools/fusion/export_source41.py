"""Export a separate, inactive Fusion 4.1 source catalog from pinned primary inputs.

Python standard library only. --check recomputes and compares without writing.
Catalog membership never means a native ability, chooser unlock, or port is implemented.
"""
import argparse
import collections
import hashlib
import json
import math
from pathlib import Path, PurePosixPath
import re

REF=Path(__file__).resolve().parent/'reference'
REPO=Path(__file__).resolve().parents[2]

# Reviewed together: shooters and the torches which transform their projectiles.
# This list controls a native migration batch, never the full source catalog.
FIRST_FAMILY_PLANTS=(0, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 16, 17, 18, 19, 22, 23, 24, 26, 27, 28, 30, 31, 32, 33, 35, 36, 902, 916, 923, 1000, 1001, 1006, 1008, 1009, 1011, 1012, 1014, 1016, 1017, 1018, 1019, 1020, 1021, 1023, 1024, 1025, 1026, 1027, 1028, 1029, 1030, 1031, 1032, 1033, 1034, 1035, 1037, 1038, 1039, 1042, 1046, 1048, 1052, 1053, 1054, 1055, 1057, 1058, 1060, 1062, 1063, 1065, 1073, 1074, 1075, 1077, 1080, 1086, 1087, 1088, 1089, 1090, 1093, 1094, 1095, 1096, 1106, 1108, 1109, 1111, 1112, 1114, 1115, 1116, 1117, 1118, 1119, 1121, 1125, 1127, 1128, 1130, 1131, 1133, 1136, 1137, 1140, 1143, 1144, 1148, 1149, 1155, 1158, 1159, 1160, 1172, 1177, 1180, 1182, 1183, 1184, 1185, 1186, 1187, 1189, 1200, 1206, 1209, 1211, 1223, 1224, 1225, 1226, 1228, 1229, 1231, 1235, 1253, 1263, 1265, 1278, 1280, 1283, 1284, 1289, 1311, 1314, 1315, 1319, 1320, 1321, 1322, 1323, 1328, 1334, 1344, 1354, 1367, 1376, 1385, 1386, 1387, 1388, 1392, 1412, 1419, 1424, 1425, 1438, 1480, 1481, 1482, 1483, 1489, 1490, 2, 12, 15, 21, 25, 29, 37, 38, 39, 212, 213, 214, 215, 216, 224, 225, 363, 907, 911, 912, 913, 922, 925, 930, 931, 971, 972, 1036, 1040, 1044, 1045, 1049, 1051, 1056, 1059, 1066, 1067, 1068, 1069, 1070, 1071, 1072, 1082, 1092, 1097, 1098, 1099, 1100, 1101, 1102, 1105, 1107, 1110, 1113, 1124, 1134, 1135, 1138, 1139, 1141, 1142, 1145, 1146, 1152, 1153, 1156, 1162, 1163, 1166, 1169, 1171, 1178, 1197, 1201, 1233, 1258, 1259, 1264, 1267, 1268, 1269, 1270, 1274, 1275, 1276, 1282, 1288, 1294, 1336, 1345, 1357, 1389, 1391, 1394, 1414, 1415, 1418, 1427, 1430, 1431, 1440, 1452, 1461, 20, 230, 231, 232, 234, 238, 240, 241, 249, 253, 254, 303, 304, 308, 310, 900, 917, 918, 919, 924, 928, 938, 947, 954, 974, 976, 1003, 1010, 1013, 1015, 1022, 1041, 1061, 1078, 1081, 1083, 1085, 1091, 1120, 1122, 1123, 1126, 1129, 1132, 1147, 1154, 1161, 1164, 1165, 1168, 1174, 1176, 1181, 1188, 1190, 1192, 1193, 1194, 1195, 1196, 1199, 1203, 1213, 1217, 1219, 1220, 1221, 1222, 1230, 1236, 1241, 1245, 1246, 1247, 1248, 1249, 1251, 1252, 1254, 1255, 1257, 1260, 1266, 1273, 1281, 1285, 1291, 1297, 1298, 1299, 1300, 1304, 1305, 1306, 1308, 1309, 1310, 1313, 1316, 1324, 1325, 1326, 1330, 1332, 1333, 1335, 1338, 1341, 1348, 1352, 1358, 1362, 1371, 1377, 1379, 1393, 1395, 1396, 1397, 1398, 1399, 1400, 1402, 1403, 1408, 1421, 1422, 1428, 1433, 1434, 1444, 1446, 1447, 1454, 1456, 1462, 1472, 1485, 1486, 1497, 1429, 1457, 1287, 1437, 1243, 1380, 1351, 1441, 1239, 1242, 908, 1292, 1331, 1366, 929, 1359, 1360, 1361, 1356, 1488, 1501, 965, 959, 1214, 1317, 1286, 1405, 1473, 1493, 222, 1179, 1474, 5005, 5006, 5007, 1404, 1368, 1442, 1406, 1212, 977, 992, 1365, 1449, 1450, 995, 1448, 990, 1329, 40, 1384, 1355, 305, 1478, 364, 1277, 1167, 1208, 1349, 1464, 44, 1479, 957, 981, 1476, 1413, 1435, 1436, 1477, 1343, 1363, 1375, 1439, 1327, 1350, 935, 1378, 1491, 1318, 1210, 1374, 1411, 967, 1205, 970, 1238, 1004, 1005, 1216, 1295, 1312, 1443, 3000, 5001, 1407, 985, 237, 987, 989, 1445, 1064, 999, 5000, 226, 242, 301, 306, 1484, 906, 1471, 1432, 252, 996, 1076, 901, 1271, 1423, 255, 1218, 1416, 939, 1302, 235, 42, 1467, 1469, 228, 1002, 960, 350, 351, 352, 355, 358, 359, 360, 362, 353, 367, 1272, 1290, 41, 1465, 1466, 1468, 1475, 309, 354, 356, 357, 365, 368, 982, 949, 946, 1339, 1340, 1175, 1347, 1373, 1381, 1382, 1383, 984, 1007, 312, 979, 1420, 239, 361, 975, 1207, 1301, 1453, 1455, 1364, 243, 251, 1173, 250, 1043, 43, 1470, 1170, 307, 905, 963, 968, 969, 1353, 1426, 1079, 1103, 1390, 1256, 1261, 1262, 983, 933, 1191, 1215, 1250, 211, 1401, 1500, 4000, 997, 1293, 4001, 1204, 1227, 988, 1496, 1499, 936, 978, 1104, 903, 921, 1198, 1157, 964, 1303, 1451, 1460, 915, 1232, 1458, 1237, 1369, 1459, 1463, 1337, 1346, 1502, 1503, 914, 952, 940, 991, 1372, 1492, 932, 1047, 1494, 5008, 236, 953, 962, 1307, 1495, 1498, 1342, 966, 943, 1150, 1417, 248, 1370, 366, 934, 955, 302, 218, 1409, 950, 1202, 34, 1050, 941, 5003, 233, 245, 926, 1487, 244, 973, 948, 920, 998, 1084, 1234, 951, 1244, 980, 961, 5004, 311, 910, 1240, 909, 904, 1151, 223, 986, 1410, 5002, 958, 927, 956, 300, 944, 217, 221, 1279, 945, 219, 993, 994, 942, 210, 313, 937, 220, 227, 229, 256, 1296, 3500, 3501, 3502)
FIRST_FAMILY_BULLETS=(39, 43, 44, 45, 46, 55, 105, 108, 109, 112, 117, 118, 119, 121, 122, 127, 156, 172, 173, 175, 177, 201, 202, 227, 258, 259, 15, 23, 29, 30, 32, 34, 35, 37, 56, 57, 70, 74, 75, 76, 77, 78, 79, 81, 82, 90, 92, 95, 97, 104, 123, 126, 132, 133, 153, 154, 155, 194, 195, 206, 234, 246, 0, 1, 2, 3, 4, 5, 6, 8, 9, 11, 14, 22, 24, 40, 41, 42, 51, 54, 61, 62, 63, 64, 71, 86, 87, 91, 93, 98, 99, 101, 110, 168, 178, 184, 199, 220, 232, 263, 243, 179, 52, 59, 193, 181, 158, 253, 176, 186, 196, 197, 200, 242, 203, 260, 256, 120, 225, 226, 171, 204, 18, 129, 208, 210, 12, 207, 257, 7, 20, 180, 143, 229, 130, 131, 182, 10, 50, 240, 164, 261, 262, 152, 198, 21, 25, 26, 27, 28, 38, 47, 106, 100, 102, 268, 264, 266, 137, 209, 265, 267, 48, 89, 146, 187, 84, 85, 224, 111, 72, 159, 160, 161, 162, 163, 252, 58, 135, 169, 170, 188, 212, 213, 214, 215, 216, 222, 166, 140, 141, 107, 144, 145, 147, 189, 190, 205, 239, 250, 251, 254, 255, 249, 49, 235, 236, 237, 238, 116, 228, 247)
# New source IDs append after every frozen native catalog/dense index.
FIRST_FAMILY_APPENDED_BULLETS=(105, 108, 109, 175, 227, 177, 117, 118, 121, 122, 156, 172, 173, 258, 259, 112, 119, 201, 202, 127, 104, 123, 126, 132, 133, 153, 154, 155, 194, 195, 206, 234, 246, 110, 168, 178, 184, 199, 220, 232, 263, 243, 179, 193, 181, 158, 253, 176, 186, 196, 197, 200, 242, 203, 260, 256, 120, 225, 226, 171, 204, 129, 208, 210, 207, 257, 180, 143, 229, 130, 131, 182, 240, 164, 261, 262, 152, 198, 159, 160, 161, 162, 163, 252, 135, 169, 170, 188, 212, 213, 214, 215, 216, 222, 166, 249, 235, 236, 237, 238, 228, 247)
FIRST_FAMILY_APPENDED_PLANTS=(1319, 1322, 1412, 1263, 1284, 1328, 1385, 1386, 1387, 1388, 1209, 1211, 1280, 1314, 1315, 1489, 1490, 1200, 1235, 1278, 1283, 1289, 1311, 1323, 1334, 1376, 36, 1425, 35, 1223, 1224, 1225, 1226, 1265, 1480, 1481, 1482, 1483, 1320, 1321, 1206, 1228, 1229, 1231, 1253, 1344, 1354, 1367, 1392, 1419, 1424, 1438, 37, 38, 39, 212, 213, 214, 215, 216, 224, 225, 363, 971, 972, 1197, 1201, 1233, 1258, 1259, 1264, 1267, 1268, 1269, 1270, 1274, 1275, 1276, 1282, 1288, 1294, 1336, 1345, 1357, 1389, 1391, 1394, 1414, 1415, 1418, 1427, 1430, 1431, 1440, 1452, 1461, 230, 231, 232, 234, 238, 240, 303, 304, 308, 310, 947, 954, 974, 976, 1193, 1194, 1195, 1196, 1199, 1203, 1213, 1217, 1219, 1220, 1221, 1222, 1230, 1236, 1241, 1245, 1246, 1247, 1248, 1249, 1251, 1252, 1254, 1255, 1257, 1260, 1266, 1273, 1281, 1285, 1291, 1297, 1298, 1299, 1300, 1304, 1305, 1306, 1308, 1309, 1310, 1313, 1316, 1324, 1325, 1326, 1330, 1332, 1333, 1335, 1338, 1341, 1348, 1352, 1358, 1362, 1371, 1377, 1379, 1393, 1395, 1396, 1397, 1398, 1399, 1400, 1402, 1403, 1408, 1421, 1422, 1428, 1433, 1434, 1444, 1446, 1447, 1454, 1456, 1462, 1472, 1485, 1486, 1497, 1429, 1457, 1287, 1437, 1243, 1380, 1351, 1441, 1239, 1242, 1292, 1331, 1366, 1359, 1360, 1361, 1356, 1488, 1501, 965, 959, 1214, 1317, 1286, 1405, 1473, 1493, 222, 1474, 5005, 5006, 5007, 1404, 1368, 1442, 1406, 1212, 977, 992, 1365, 1449, 1450, 995, 1448, 990, 1329, 40, 1384, 1355, 305, 1478, 364, 1277, 1208, 1349, 1464, 44, 1479, 957, 981, 1476, 1413, 1435, 1436, 1477, 1343, 1363, 1375, 1439, 1327, 1350, 1378, 1491, 1318, 1210, 1374, 1411, 967, 1205, 970, 1238, 1216, 1295, 1312, 1443, 3000, 5001, 1407, 985, 237, 987, 989, 1445, 1064, 999, 5000, 226, 242, 301, 306, 1484, 1471, 1432, 996, 1271, 1423, 1218, 1416, 939, 1302, 235, 42, 1467, 1469, 228, 960, 350, 351, 352, 355, 358, 359, 360, 362, 353, 367, 1272, 1290, 41, 1465, 1466, 1468, 1475, 309, 354, 356, 357, 365, 368, 982, 949, 946, 1339, 1340, 1347, 1373, 1381, 1382, 1383, 984, 312, 979, 1420, 239, 361, 975, 1207, 1301, 1453, 1455, 1364, 43, 1470, 307, 963, 968, 969, 1353, 1426, 1390, 1256, 1261, 1262, 983, 1215, 1250, 211, 1401, 1500, 4000, 997, 1293, 4001, 1204, 1227, 988, 1496, 1499, 978, 1198, 964, 1303, 1451, 1460, 1232, 1458, 1237, 1369, 1459, 1463, 1337, 1346, 1502, 1503, 952, 940, 991, 1372, 1492, 1494, 5008, 236, 953, 962, 1307, 1495, 1498, 1342, 966, 1370, 366, 955, 302, 218, 1409, 950, 1202, 941, 5003, 973, 951, 1244, 980, 961, 311, 1240, 223, 1410, 5002, 300, 944, 217, 221, 219, 993, 994, 942, 210, 313, 220, 227, 229, 1296, 3500, 3501, 3502)
FIRST_FAMILY_ZOMBIES=(55, 84, 85, 0, 2, 4, 9, 1, 38, 39, 41, 42, 21, 22, 23, 48, 103, 106, 107, 3, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 40, 43, 44, 45, 46, 47, 49, 58, 77, 79, 81, 82, 87, 91, 97, 100, 101, 102, 104, 108, 109, 111, 112, 113, 114, 115, 116, 117, 118, 119, 122, 123, 124, 130, 131, 133, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 216, 217, 218, 219, 220, 221, 222, 224, 225, 227, 248, 303, 304, 305, 306, 318, 51, 56, 57, 59, 60, 62, 64, 65, 66, 72, 74, 78, 80, 83, 86, 88, 95, 96, 98, 120, 125, 126, 127, 128, 129, 239, 242, 253, 254, 256, 257, 258, 259, 262, 300, 301, 302, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 333, 334, 335, 336, 337, 338, 89, 90, 121, 75, 63, 67, 68, 61, 134, 50, 245, 236, 330, 331, 332, 132, 223, 54, 52, 250, 69, 232, 70, 251, 252, 92, 93, 94, 99, 76, 240, 233, 241, 71, 237, 249, 226, 243, 246, 247, 255, 229, 230, 231, 228, 244, 73, 135, 234, 235, 260, 261, 105, 110, 53, 339, 215, 238)
FIRST_FAMILY_APPENDED_ZOMBIES=(55, 84, 85, 1, 58, 77, 79, 81, 82, 87, 91, 97, 122, 123, 124, 130, 131, 133, 225, 227, 248, 303, 304, 305, 306, 318, 51, 56, 57, 59, 60, 62, 64, 65, 66, 72, 74, 78, 80, 83, 86, 88, 95, 96, 98, 120, 125, 126, 127, 128, 129, 239, 242, 253, 254, 256, 257, 258, 259, 262, 300, 301, 302, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 333, 334, 335, 336, 337, 338, 89, 90, 121, 75, 63, 67, 68, 61, 134, 50, 245, 236, 330, 331, 332, 132, 223, 54, 52, 250, 69, 232, 70, 251, 252, 92, 93, 94, 99, 76, 233, 240, 241, 71, 237, 249, 226, 243, 246, 247, 255, 228, 229, 230, 231, 244, 73, 135, 234, 235, 260, 261, 53, 339, 238)
# Existing native IDs absent from the frozen almanac append only to book order.
FIRST_FAMILY_BOOK_ONLY_ZOMBIES=(41, 42, 44, 46, 119, 211)

def require(condition,message):
    if not condition:raise ValueError(message)

def read_json(path):return json.loads(path.read_text(encoding='utf-8-sig'))
def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def encoded(value):return (json.dumps(value,ensure_ascii=False,indent=2)+'\n').encode('utf-8')

def relative_path(value):
    require(isinstance(value,str) and value and '\\' not in value and ':' not in value,'Nonportable source path')
    p=PurePosixPath(value)
    require(not p.is_absolute() and all(x not in ('','.','..') for x in value.split('/')),'Escaping source path: '+value)
    return p

class Inputs:
    def __init__(self,root):self.root=root.resolve();self.dirs={};self.hashes={}
    def path(self,relative,directory=False):
        current=self.root
        for part in relative_path(relative).parts:
            if current not in self.dirs:
                values=collections.defaultdict(list)
                for child in current.iterdir():values[child.name.casefold()].append(child)
                self.dirs[current]=values
            matches=self.dirs[current].get(part.casefold(),[])
            require(len(matches)==1,'Missing or case-ambiguous source path: '+relative)
            current=matches[0]
            require(not current.is_symlink(),'Source symlink is not an exact export: '+relative)
        require(current.is_dir() if directory else current.is_file(),'Wrong source input kind: '+relative)
        require(current.resolve().is_relative_to(self.root),'Source input escapes root: '+relative)
        return current
    def proof(self,relative,expected=None):
        path=self.path(relative);actual=digest(path)
        require(expected is None or actual==expected,'Source SHA mismatch: '+relative)
        actual_relative=path.relative_to(self.root).as_posix()
        self.hashes[actual_relative]={'sha256':actual,'bytes':path.stat().st_size}
        return path

def dump_types(text):
    """Keep namespace identity; do not merge global and NewTravel.PlantType."""
    result={}
    for m in re.finditer(r'^// Namespace: ([^\n]*)\n(.*?)(?=^// Namespace: |\Z)',text,re.M|re.S):
        namespace=m[1].strip();body=m[2]
        decl=re.search(r'^(?:(?:public|private|protected|internal|abstract|sealed|static|readonly|ref|unsafe)\s+)+(class|struct|enum|interface) (.+?) // TypeDefIndex: (\d+)\s*$',body,re.M)
        if not decl:continue
        name,_,bases=decl[2].partition(' : ');key=(namespace+'.' if namespace else '')+name
        if key in result:
            require(key not in ('PlantType','ZombieType','BulletType','Plant','Zombie','Entity'),'Duplicate primary gameplay type: '+key)
            key+='#'+decl[3]
        result[key]={'namespace':namespace,'name':name,'kind':decl[1],'bases':bases,
                     'values':[{'name':n,'id':int(v)} for n,v in re.findall(r'^\s*public const \w+ (\w+) = (-?\d+);',body,re.M)] if decl[1]=='enum' else []}
    return result

def index(rows,field,label):
    result={}
    for row in rows:
        key=row[field];require(key not in result,'Duplicate '+label+': '+str(key));result[key]=row
    return result

def validate_asset_set(inputs,folder,expected):
    directory=inputs.path(folder,directory=True)
    actual={p.relative_to(inputs.root).as_posix().casefold() for p in directory.rglob('*.asset')}
    require(actual=={path.casefold() for path in expected},'Unpinned or missing data asset in '+folder)

def scalar(text,name):
    match=re.search(r'^\s+'+re.escape(name)+r':\s*(.*?)\s*$',text,re.M)
    require(match is not None,'Missing serialized field '+name)
    return match[1]

def source_class(text):
    ns=re.search(r'\bnamespace\s+([\w.]+)',text)
    classes=re.findall(r'\bclass\s+([\w]+)\s*(?::|\{|\n)',text)
    require(bool(classes),'Source MonoScript has no class declaration')
    return ((ns[1]+'.') if ns else '')+classes[0]

def derives(types,key,parent):
    seen=set()
    while key in types and key not in seen:
        if key==parent:return True
        seen.add(key);entry=types[key];base=entry['bases'].split(',')[0].strip()
        local=(entry['namespace']+'.'+base) if entry['namespace'] else base
        key=local if local in types else base
    return False

def root_class(inputs,relative,types,scripts,parent):
    path=inputs.proof(relative);text=path.read_text(encoding='utf-8-sig')
    documents=re.findall(r'^--- !u!(\d+) &(-?\d+)\s*\n(.*?)(?=^--- !u!|\Z)',text,re.M|re.S)
    docs={int(fid):(int(kind),body) for kind,fid,body in documents}
    require(len(docs)==len(documents),'Duplicate prefab fileID: '+relative)
    roots=[]
    for kind,body in docs.values():
        if kind in (4,224) and re.search(r'^  m_Father: \{fileID: 0\}',body,re.M):roots.append(int(scalar(body,'m_GameObject').split(':')[1].split('}')[0]))
    require(len(roots)==1 and roots[0] in docs,'Ambiguous prefab root: '+relative)
    components={int(x) for x in re.findall(r'component: \{fileID: (-?\d+)\}',docs[roots[0]][1])}
    matches=[]
    for fid in components:
        if fid not in docs or docs[fid][0]!=114:continue
        body=docs[fid][1];guid=re.search(r'm_Script: \{fileID: -?\d+, guid: ([0-9a-f]{32}),',body)
        if not guid or guid[1] not in scripts:continue
        require(re.search(r'^  m_GameObject: \{fileID: '+str(roots[0])+r'\}',body,re.M) is not None,'Root component belongs to a different GameObject')
        proof=scripts[guid[1]]
        meta=inputs.proof(proof['metaPath'],proof['metaSha256']);cs=inputs.proof(proof['path'],proof['sha256'])
        require(re.search(r'^guid: '+guid[1]+r'$',meta.read_text(encoding='utf-8-sig'),re.M) is not None,'Script GUID mismatch')
        cls=source_class(cs.read_text(encoding='utf-8-sig'))
        if not derives(types,cls,parent):continue
        serialized=re.search(r'^  the'+parent+r'Type: (-?\d+)\s*$',body,re.M)
        matches.append({'className':cls,'scriptGuid':guid[1],'script':proof['path'],'scriptMeta':proof['metaPath'],
                        'rootGameObjectFileId':roots[0],'componentFileId':fid,
                        'serializedKind':int(serialized[1]) if serialized else None,
                        'mappingStatus':'sourceLoaderAndRootScriptGuidVerified_behaviorUnverified'})
    require(len(matches)==1,'Expected one '+parent+' root MonoScript: '+relative+' ('+str(len(matches))+')')
    return matches[0]

def data_script(inputs,text,scripts,expected):
    guid=re.search(r'm_Script: \{fileID: -?\d+, guid: ([0-9a-f]{32}),',text)
    require(guid is not None and guid[1] in scripts,'Unknown data-asset MonoScript GUID')
    record=scripts[guid[1]]
    inputs.proof(record['metaPath'],record['metaSha256'])
    cs=inputs.proof(record['path'],record['sha256'])
    require(source_class(cs.read_text(encoding='utf-8-sig'))==expected,'Wrong data-asset MonoScript class')

def field_hash(row):
    fields={k:row.get(k,'') for k in ['name','info','introduce','cost']}
    return hashlib.sha256(json.dumps(fields,ensure_ascii=False,sort_keys=True,separators=(',',':')).encode('utf-8')).hexdigest()

def almanac(inputs,relative,group,ids,expected):
    rows=read_json(inputs.proof(relative))[group];require(len(rows)==expected,'Unexpected '+group+' almanac count')
    key='seedType' if group=='plants' else 'theZombieType';result=index(rows,key,group+' almanac ID')
    for ident,row in result.items():
        require(type(ident) is int and ident>=0 and ident in ids,'Unknown almanac ID')
        require(all(isinstance(row.get(k,''),str) for k in ['name','info','introduce','cost']),'Malformed almanac text')
    return result

def number(text,integral=False):
    value=float(text);require(math.isfinite(value),'Nonfinite serialized number')
    require(not integral or value.is_integer(),'Nonintegral serialized integer')
    require(-2147483648<=value<=2147483647 if integral else abs(value)<=3.402823466e38,'Serialized number exceeds source field range')
    return int(value) if integral else value

def cpp_string(value):
    return '"'+''.join(chr(b) if 32<=b<127 and chr(b) not in '\\"' and not 48<=b<=57 else '\\'+chr(b) if chr(b) in '\\"' else '\\%03o'%b for b in value.encode('utf-8'))+'"'
def cpp_float(value):
    value=format(value,'.9g');return value+('f' if '.' in value or 'e' in value else '.0f')

def generate(source,assets,primary):
    ref_paths=[REF/name for name in ['source-foundation-4.1.json','recipes-4.1.json','zombie-source-4.1.json']]
    ref,recipe_ref,zombie_ref=[read_json(path) for path in ref_paths]
    expected=ref['expected'];source=source.resolve();inputs=Inputs(assets)
    for other in [recipe_ref,zombie_ref]:require(other['sourceBinarySha256']==ref['sourceBinarySha256'],'Mixed source cohorts')
    require(digest(source/'GameAssembly.dll')==ref['sourceBinarySha256'],'Source GameAssembly SHA mismatch')
    dump=source/'il2cppdumper/dump.cs';require(digest(dump)==ref['sourceDumpSha256'],'Source dump SHA mismatch')
    primary_inputs=Inputs(primary)
    for record in ref['primaryEvidence']+recipe_ref['primaryEvidence']+zombie_ref.get('primaryEvidence',[]):primary_inputs.proof(record['path'],record['sha256'])
    types=dump_types(dump.read_text(encoding='utf-8-sig'))
    enums={name:types[name]['values'] for name in ['PlantType','ZombieType','BulletType']}
    enum_ids={name:index(rows,'id',name+' ID') for name,rows in enums.items()}
    enum_names={name:index(rows,'name',name+' name') for name,rows in enums.items()}
    require(len(enum_ids['PlantType'])==expected['plantEnum'] and len(enum_ids['ZombieType'])==expected['zombieEnum'],'Unexpected source enum profile')
    for relative,sha in ref['assetSha256'].items():inputs.proof(relative,sha)
    ptext=almanac(inputs,'Resources/LawnStrings.json','plants',enum_ids['PlantType'],expected['plantAlmanac'])
    ztext=almanac(inputs,'Resources/ZombieStrings.json','zombies',enum_ids['ZombieType'],expected['zombieAlmanac'])
    stats={};disabled=set()
    fields=[('attackInterval','attackIntervalSeconds',False),('produceInterval','productionIntervalSeconds',False),('attackDamage','damage',True),('maxHealth','maxHealth',True),('cd','rechargeSeconds',False),('cost','sunCost',True)]
    stat_paths=[r for r in ref['assetSha256'] if r.lower().startswith('resources/data/plants/') and r.endswith('.asset')]
    validate_asset_set(inputs,'Resources/data/plants',stat_paths)
    for relative in stat_paths:
        path=inputs.proof(relative,ref['assetSha256'][relative]);text=path.read_text(encoding='utf-8-sig');name=scalar(text,'thePlantType')
        data_script(inputs,text,ref['scriptGuids'],'PlantDataAsset')
        require(name in enum_names['PlantType'],'Unknown PlantDataAsset type: '+name);ident=enum_names['PlantType'][name]['id']
        require(ident not in stats,'Duplicate PlantDataAsset ID');has=scalar(text,'hasStats');require(has in ('0','1'),'Invalid hasStats')
        values={target:number(scalar(text,field),integral) for field,target,integral in fields}
        # Cost is signed source data: some special cards refund sun.
        if has=='1':require(values['maxHealth']>0 and all(v>=0 for k,v in values.items() if k!='sunCost'),'Invalid enabled plant base stats')
        else:disabled.add(ident)
        stats[ident]={'hasStats':has=='1','values':values,'sourceAsset':path.relative_to(inputs.root).as_posix(),
                      'layer':scalar(text,'layer'),'categories':re.findall(r'^  - (.+)$',text,re.M)}
    require(set(stats)==set(enum_ids['PlantType']) and len(stats)==expected['plantStatsAssets'],'Incomplete PlantDataAsset coverage')
    require(sum(r['hasStats'] for r in stats.values())==expected['plantEnabledStats'],'Unexpected enabled plant stats profile')
    bindings=index(ref['plantBindings'],'id','plant loader ID')
    require(set(bindings)==set(ptext) and len(bindings)==expected['plantBindings'],'Plant loader/almanac totality mismatch')
    plants=[]
    for ident,enum in sorted(enum_ids['PlantType'].items()):
        binding=bindings.get(ident);data=stats[ident];asset=None
        if binding:
            for mode in ['runtime','preview']:inputs.proof(binding[mode]['prefab'],binding[mode]['sha256'])
            asset={'loader':binding,'rootClass':root_class(inputs,binding['runtime']['prefab'],types,ref['scriptGuids'],'Plant')}
        plants.append({'id':ident,'enumName':enum['name'],'stats':data,'almanac':ptext.get(ident),'assets':asset,
                       'runtimeImplemented':False,'chooserEligibility':'Unverified','sourceFieldsSha256':field_hash(ptext[ident]) if ident in ptext else None})

    zstats=index(zombie_ref['dataAssets'],'id','zombie data ID');zb=index(zombie_ref['loaderBindings'],'id','zombie loader ID')
    validate_asset_set(inputs,'Resources/data/zombies',[r['path'] for r in zstats.values()])
    require(set(zstats)==set(enum_ids['ZombieType']) and len(zstats)==expected['zombieStatsAssets'],'Incomplete ZombieDataAsset coverage')
    zombies=[]
    for ident,enum in sorted(enum_ids['ZombieType'].items()):
        proof=zstats[ident];path=inputs.proof(proof['path'],proof['sha256']);text=path.read_text(encoding='utf-8-sig')
        data_script(inputs,text,ref['scriptGuids'],'ZombieDataAsset')
        require(scalar(text,'theZombieType')==enum['name'] and proof['enumName']==enum['name'],'ZombieDataAsset identity mismatch')
        require((scalar(text,'hasStats')=='1')==proof['hasStats'],'ZombieDataAsset enabled mismatch')
        values={key:number(scalar(text,key),key not in ('armor','cd')) for key in proof['values']}
        require(values==proof['values'],'ZombieDataAsset value mismatch')
        water=scalar(text,'waterForm');require(water in enum_names['ZombieType'],'Unknown zombie water form')
        require(water==proof['waterForm'],'ZombieDataAsset water form mismatch')
        asset=None
        if ident>=0:
            candidates=zb[ident]['exportedCandidates'];require(len(candidates)==1 and zb[ident]['exportedMatch'],'Unresolved zombie source binding')
            candidate=candidates[0];inputs.proof(candidate['path'],candidate['sha256'])
            root=root_class(inputs,candidate['path'],types,ref['scriptGuids'],'Zombie')
            require(root['className']==candidate['class'],'Zombie root class differs from primary audit')
            asset={'loader':zb[ident],'rootClass':root}
        zombies.append({'id':ident,'enumName':enum['name'],'stats':{'hasStats':proof['hasStats'],'values':values,'sourceAsset':path.relative_to(inputs.root).as_posix(),'categories':proof['categories'],'waterForm':water},
                        'almanac':ztext.get(ident),'assets':asset,'runtimeImplemented':False,'sourceFieldsSha256':field_hash(ztext[ident]) if ident in ztext else None})
    require(sum(r['stats']['hasStats'] for r in zombies)==expected['zombieEnabledStats'],'Unexpected enabled zombie profile')
    require(sum(r['assets'] is not None for r in zombies)==expected['zombieBindings'],'Unexpected zombie loader count')

    table={};parents={};duplicates=[];basic=set(recipe_ref['basicPlantIds'])
    for sequence,row in enumerate(recipe_ref['orderedWrites']):
        require(row['sequence']==sequence,'Recipe write order gap')
        require(all(row[k] in enum_ids['PlantType'] for k in ['existing','used','result']),'Unknown recipe plant ID')
        key=(row['existing'],row['used'])
        if key in table:duplicates.append({'existing':key[0],'used':key[1],'oldResult':table[key]['result'],'newResult':row['result']})
        table[key]=row
        if row['result'] not in basic and row['result'] not in parents:parents[row['result']]=[row['existing'],row['used']]
    require(len(table)==expected['recipes'] and len(parents)==recipe_ref['expectedCounts']['parentNodeEntries'],'Unexpected recipe replay profile')
    require(all(row[k] in bindings for row in table.values() for k in ['existing','used','result']),'Recipe source binding missing')
    recipes=[{'existing':a,'used':b,'result':row['result'],'sourceWriteSequence':row['sequence']} for (a,b),row in sorted(table.items())]
    evolution=read_json(inputs.proof('Resources/PlantEvolutionData.json'))
    provenance={'sourceVersion':'4.1','sourceFiles':{'GameAssembly.dll':ref['sourceBinarySha256'],'il2cppdumper/dump.cs':ref['sourceDumpSha256']},
                'referenceFiles':{path.relative_to(REPO).as_posix():digest(path) for path in ref_paths},
                'primaryEvidence':primary_inputs.hashes,'sourceAssets':dict(sorted(inputs.hashes.items()))}
    manifest={'schema':1,'sourceVersion':'4.1','activeRuntime':False,'runtimeImplemented':False,
              'counts':{'plantEnum':len(plants),'plantNonnegative':sum(r['id']>=0 for r in plants),'plantStatsEnabled':sum(r['stats']['hasStats'] for r in plants),'plantAlmanac':len(ptext),'plantSourceBindings':len(bindings),
                        'zombieEnum':len(zombies),'zombieNonnegative':sum(r['id']>=0 for r in zombies),'zombieStatsEnabled':sum(r['stats']['hasStats'] for r in zombies),'zombieAlmanac':len(ztext),'zombieSourceBindings':sum(r['assets'] is not None for r in zombies),
                        'recipeDirectionalEntries':len(recipes),'recipeOrderedWrites':len(recipe_ref['orderedWrites']),'recipeParents':len(parents)},
              'limitations':['Catalog/source prefab identity is not implemented native gameplay.','Serialized base stats do not include actor overrides/difficulty/buffs.','Chooser/unlock/terrain/campaign admission is unverified.','Random recipes are runtime remaps; only baseline recipe table is exported.','Generated C++ arrays are inactive source41 cohorts, not included by runtime.']}
    native=['// Inactive Fusion4.1 source cohort; generated by export_source41.py.\n','static const FusionPlantDefinition kFusionSource41Plants[] = {\n']
    for row in plants:
        if row['id']<0:continue
        st=row['stats'];v=st['values'];name=(row['almanac'] or {}).get('name',row['enumName'])
        values=[str(row['id']),cpp_string(row['enumName']),cpp_string(name),cpp_float(v['attackIntervalSeconds']),cpp_float(v['productionIntervalSeconds']),str(v['damage']),str(v['maxHealth']),cpp_float(v['rechargeSeconds']),str(v['sunCost']),str(st['hasStats']).lower(),str(row['almanac'] is not None).lower()]
        native.append('    {'+', '.join(values)+'},\n')
    native.append('};\nstatic const FusionZombieStats kFusionSource41ZombieBaseStats[] = {\n')
    for row in zombies:
        if row['id']<0:continue
        v=row['stats']['values'];native.append('    {'+', '.join(str(v) for v in [row['id'],v['theAttackDamage'],v['theMaxHealth'],v['theFirstArmorMaxHealth'],v['theSecondArmorMaxHealth']])+'},\n')
    native.append('};\nstatic const FusionRecipe kFusionSource41Recipes[] = {\n')
    native.extend('    {%d, %d, %d},\n'%(r['existing'],r['used'],r['result']) for r in recipes);native.append('};\n')
    output={name:encoded(value) for name,value in [('plants.json',plants),('zombies.json',zombies),('enums.json',enums),('recipes.json',{'directional':True,'entries':recipes,'parents':[{'result':key,'parents':value} for key,value in sorted(parents.items())],'initializationOrder':recipe_ref['initializationOrder'],'repeatedWrites':duplicates}),('evolution.json',evolution),('manifest.json',manifest),('provenance.json',provenance)]}
    output['FusionSource41Data.inc']=''.join(native).encode('ascii')
    return output,manifest

def first_family(files):
    require(len(set(FIRST_FAMILY_ZOMBIES))==len(FIRST_FAMILY_ZOMBIES),'Duplicate first-family zombie ID')
    require(len(set(FIRST_FAMILY_APPENDED_ZOMBIES))==len(FIRST_FAMILY_APPENDED_ZOMBIES),'Duplicate appended zombie ID')
    require(set(FIRST_FAMILY_APPENDED_ZOMBIES)<=set(FIRST_FAMILY_ZOMBIES),'Appended zombie lacks source lookup')
    require(len(set(FIRST_FAMILY_BOOK_ONLY_ZOMBIES))==len(FIRST_FAMILY_BOOK_ONLY_ZOMBIES),'Duplicate book-only zombie ID')
    require(set(FIRST_FAMILY_BOOK_ONLY_ZOMBIES)<=set(FIRST_FAMILY_ZOMBIES),'Book-only zombie lacks source lookup')
    require(not set(FIRST_FAMILY_BOOK_ONLY_ZOMBIES)&set(FIRST_FAMILY_APPENDED_ZOMBIES),'Book-only zombie duplicates native append')
    require(len(set(FIRST_FAMILY_PLANTS))==len(FIRST_FAMILY_PLANTS),'Duplicate first-family plant ID')
    require(len(set(FIRST_FAMILY_APPENDED_PLANTS))==len(FIRST_FAMILY_APPENDED_PLANTS),'Duplicate appended plant ID')
    require(set(FIRST_FAMILY_APPENDED_PLANTS)<=set(FIRST_FAMILY_PLANTS),'Appended plant lacks source lookup')
    require(len(set(FIRST_FAMILY_APPENDED_BULLETS))==len(FIRST_FAMILY_APPENDED_BULLETS),'Duplicate appended bullet ID')
    require(set(FIRST_FAMILY_APPENDED_BULLETS)<=set(FIRST_FAMILY_BULLETS),'Appended bullet lacks source lookup')
    require(all(ident>102 for ident in FIRST_FAMILY_APPENDED_BULLETS),'Appended bullet collides with frozen legacy prefix')
    plants=index(json.loads(files['plants.json']),'id','plant')
    bullets=index(json.loads(files['enums.json'])['BulletType'],'id','bullet')
    native=['// Generated by export_source41.py --first-family from verified source4.1 inputs.\n',
            'static constexpr FusionPlantId kFusionSource41AppendedPlantIds[] = {'+','.join(map(str,FIRST_FAMILY_APPENDED_PLANTS))+'};\n',
            'static constexpr FusionPlantDefinition kFusionSource41FirstPlants[] = {\n']
    for ident in sorted(FIRST_FAMILY_PLANTS):
        require(ident in plants,'Missing first-family plant '+str(ident))
        row=plants[ident];st=row['stats'];v=st['values']
        require(st['hasStats'] and row['almanac'] is not None and row['assets'] is not None,
                'Incomplete first-family plant '+str(ident))
        values=[str(ident),cpp_string(row['enumName']),cpp_string(row['almanac']['name']),
                cpp_float(v['attackIntervalSeconds']),cpp_float(v['productionIntervalSeconds']),
                str(v['damage']),str(v['maxHealth']),cpp_float(v['rechargeSeconds']),str(v['sunCost']),'true','true']
        native.append('    {'+', '.join(values)+'},\n')
    native.append('};\nstatic constexpr FusionEntityName kFusionSource41FirstBullets[] = {\n')
    for ident in sorted(FIRST_FAMILY_BULLETS):
        require(ident in bullets,'Missing first-family bullet '+str(ident))
        name=cpp_string(bullets[ident]['name'])
        native.append('    {'+str(ident)+', '+name+', '+name+'},\n')
    native.append('};\nstatic constexpr uint16_t kFusionSource41AppendedBulletIds[] = {'+','.join(map(str,FIRST_FAMILY_APPENDED_BULLETS))+'};\nstatic constexpr FusionAlmanacEntry kFusionSource41FirstAlmanac[] = {\n')
    for ident in sorted(FIRST_FAMILY_PLANTS):
        row=plants[ident];text=row['almanac']
        require(row['sourceFieldsSha256'] is not None,'Missing first-family almanac hash')
        native.append('    {'+str(ident)+', '+', '.join(cpp_string(x) for x in
            (text['name'],text['info'],text['introduce'],text['cost'],row['sourceFieldsSha256']))+'},\n')
    native.append('};\n')
    zombies=index(json.loads(files['zombies.json']),'id','zombie')
    native.append('static constexpr uint16_t kFusionSource41AppendedZombieIds[] = {'+','.join(map(str,FIRST_FAMILY_APPENDED_ZOMBIES))+'};\n')
    native.append('static constexpr uint16_t kFusionSource41BookOnlyZombieIds[] = {'+','.join(map(str,FIRST_FAMILY_BOOK_ONLY_ZOMBIES))+'};\n')
    native.append('static constexpr FusionEntityName kFusionSource41FirstZombies[] = {\n')
    for ident in sorted(FIRST_FAMILY_ZOMBIES):
        require(ident in zombies,'Missing first-family zombie '+str(ident))
        row=zombies[ident]
        internal=row['almanac'] is None and row['stats']['hasStats'] and \
            row['stats']['values']['summonLevel']==0 and row['stats']['values']['summonWeight']==0
        require(row['stats']['hasStats'] and (row['almanac'] is not None or internal) and row['assets'] is not None,
                'Incomplete first-family zombie '+str(ident))
        name=row['enumName'] if internal else row['almanac']['name']
        native.append('    {'+str(ident)+', '+cpp_string(row['enumName'])+', '+cpp_string(name)+'},\n')
    native.append('};\nstatic constexpr FusionZombieStats kFusionSource41FirstZombieStats[] = {\n')
    for ident in sorted(FIRST_FAMILY_ZOMBIES):
        v=zombies[ident]['stats']['values']
        native.append('    {'+', '.join(map(str,(ident,v['theAttackDamage'],v['theMaxHealth'],v['theFirstArmorMaxHealth'],v['theSecondArmorMaxHealth'])))+'},\n')
    native.append('};\nstatic constexpr FusionAlmanacEntry kFusionSource41FirstZombieAlmanac[] = {\n')
    for ident in sorted(FIRST_FAMILY_ZOMBIES):
        row=zombies[ident];text=row['almanac']
        if text is None:continue
        require(row['sourceFieldsSha256'] is not None,'Missing first-family zombie almanac hash')
        native.append('    {'+str(ident)+', '+', '.join(cpp_string(x) for x in
            (text['name'],text['info'],text['introduce'],text.get('cost',''),row['sourceFieldsSha256']))+'},\n')
    native.append('};\n')
    content=''.join(native).encode('ascii')
    return {'FusionSource41CohortData.inc':content,
            'first-family.json':encoded({'sourceVersion':'4.1','plants':FIRST_FAMILY_PLANTS,
                'bullets':FIRST_FAMILY_BULLETS,'zombies':FIRST_FAMILY_ZOMBIES,'cppSha256':hashlib.sha256(content).hexdigest(),
                'sourceOutputSha256':{k:hashlib.sha256(files[k]).hexdigest() for k in ('plants.json','zombies.json','enums.json')},
                'limitations':['Native behavior, assets and network validation are separate acceptance requirements.']})}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,required=True,help='Directory containing GameAssembly.dll and il2cppdumper/dump.cs')
    parser.add_argument('--assets',type=Path,required=True,help='AssetRipper ExportedProject/Assets directory')
    parser.add_argument('--primary-root',type=Path,required=True,help='Portable root containing the referenced ghidra/ and plants/recipes41/ proof files')
    parser.add_argument('--output',type=Path,required=True,help='Separate inactive output directory; existing runtime assets are forbidden')
    parser.add_argument('--check',action='store_true',help='Compare generated bytes; write nothing')
    parser.add_argument('--first-family',action='store_true',help='Also emit the bounded first native migration cohort')
    args=parser.parse_args();output=args.output.resolve()
    for forbidden in [REPO/'assets/fusion',args.assets.resolve(),args.source.resolve()]:require(not output.is_relative_to(forbidden.resolve()),'Output would overwrite source/runtime assets')
    files,manifest=generate(args.source,args.assets,args.primary_root)
    if args.first_family:files.update(first_family(files))
    if args.check:
        for name,data in files.items():require((output/name).is_file() and (output/name).read_bytes()==data,'Generated output differs: '+name)
    else:
        output.mkdir(parents=True,exist_ok=True)
        for name,data in files.items():(output/name).write_bytes(data)
    print(json.dumps({'status':'Passed','operation':'check' if args.check else 'export','counts':manifest['counts']},sort_keys=True))

if __name__=='__main__':main()
