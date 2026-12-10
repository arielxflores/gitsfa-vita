# b142 (GitHub #13: "F-MAS G1 has misaligned iron sight ... Same for F2020 and UMP-45S1"): the sight picture of every iron-sight
# gun as the engine aims it - the aimed idle's first frame, the weapon's ADS offset (weapons.txt / vminfo.json), the aimed
# viewmodel fovy - with the gun's own meshes only (the arms are left out), the middle of the screen cut out and enlarged,
# a cross on the view axis (where the shots go). One sheet for all; numbers per gun on stdout.
# usage: python3 ads_check.py <data folder with vm_*.gvm> <vminfo.json> <out.png> [short,short,...]
import sys,os,json,hashlib,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import vmgl
from PIL import Image,ImageDraw
ADS_FOV=11.5
IRON='m4a1 ak47 k2 arx160 hk417 f2000 famas x95r c30 c26a evo kacpdw mp5k mpx pp2000 ump45 mp5 870 m249 mg33 l86 mg36 seburomg ksg sta12 uss12'.split()
ARMS=('de547947','06200388')   # (the first-person arms' two textures, the same in every vm_*.gvm: left out)
def tex_hash(G,i):
    w,h,fmt,mm=G['texs'][i];return hashlib.md5(mm[0]).hexdigest()[:8]
def sight_picture(G,off,W=960,H=544,C=80,Z=3):
    hide=[i for i,m in enumerate(G['meshes']) if tex_hash(G,m['tex']) in ARMS]
    im=vmgl.render(G,('ads_idle',0.0),ADS_FOV,off,W=W,H=H,hide=hide,ads=1.0,clear=(0.55,0.62,0.70))
    a=np.asarray(im).astype(int);bg=np.array([140,158,178]);gun=np.abs(a-bg).sum(2)>30
    # the gun's silhouette in the column through the middle: the nearest covered pixel above / below the view axis
    col=gun[:,W//2];up=next((H//2-y for y in range(H//2,-1,-1) if col[y]),None);dn=next((y-H//2 for y in range(H//2,H) if col[y]),None)
    crop=im.crop((W//2-C,H//2-C,W//2+C,H//2+C)).resize((2*C*Z,2*C*Z),Image.LANCZOS)
    d=ImageDraw.Draw(crop);cx,cy=crop.size[0]//2,crop.size[1]//2
    d.line([(cx-10,cy),(cx+10,cy)],fill=(255,0,0));d.line([(cx,cy-10),(cx,cy+10)],fill=(255,0,0))
    return crop,up,dn
if __name__=='__main__':
    data,infop,out=sys.argv[1:4];which=sys.argv[4].split(',') if len(sys.argv)>4 else IRON
    info=json.load(open(infop));tiles=[]
    for s in which:
        p=os.path.join(data,'vm_%s.gvm'%s)
        if not os.path.exists(p) or s not in info: print('%-9s not there'%s);continue
        G=vmgl.load(p);off=tuple(info[s].get('ads_offset') or (0,0,-15.6))
        im,up,dn=sight_picture(G,off)
        print('%-9s ads %-22s sight err %-20s gun pixels above the axis %s, below %s'%(s,off,info[s].get('ads_sight_err_deg'),up,dn))
        ImageDraw.Draw(im).text((4,4),s,fill=(255,255,255));tiles.append(im)
    if tiles:
        n=len(tiles);cols=min(4,n);rows=(n+cols-1)//cols;w,h=tiles[0].size;sheet=Image.new('RGB',(cols*w,rows*h))
        for k,t in enumerate(tiles): sheet.paste(t,((k%cols)*w,(k//cols)*h))
        sheet.save(out);print(out)
