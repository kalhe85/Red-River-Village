# Chạy file .nds trên giả lập: pip install py-desmume; python3 tests/emu.py (từ thư mục gốc, sau build.sh)
import os;os.environ['SDL_VIDEODRIVER']='dummy';os.environ['SDL_AUDIODRIVER']='dummy'
from desmume.emulator import DeSmuME
from desmume.controls import Keys,keymask
from PIL import Image
import subprocess
e=DeSmuME();e.open('release/lang-ven-de.nds');
sy={l.split()[2]:int(l.split()[0],16) for l in subprocess.getoutput('llvm-nm build/arm9.elf').split('\n') if len(l.split())==3}
rd=lambda n:e.memory.unsigned.read_long(sy[n])
sh=[]
def run(n):
    for _ in range(n): e.cycle(False)
def shot(): sh.append(e.screenshot().convert('RGB'))
def key(k,n=5):
    e.input.keypad_add_key(keymask(k));run(n);e.input.keypad_rm_key(keymask(k));run(5)
def tap(x,y):  # cảm ứng của libnds trên DeSmuME đọc lệch +1 điểm mỗi chiều
    e.input.touch_set_pos(max(0,x-1),max(0,y-1));run(6);e.input.touch_release();run(6)
# chạm ô (cx,cy) trên bản đồ nhỏ: khu nhà mình 40x30 ô (3 điểm/ô), xóm làng 56x40 (2 điểm/ô)
ZN={'nha':(8,50,3),'lang':(12,55,2),'trong':(12,53,7)}
def go(z,cx,cy,n=500):
    ox,oy,m=ZN[z];tap(ox+cx*m+m//2,oy+cy*m+m//2);run(n)
T=[]
def perf(n=60):
    m=0
    for _ in range(n): run(2);m=max(m,rd('dbgTicks'))
    T.append(round(m/131.072*4/4,1)); 
run(120);shot();tap(128,55);run(60);shot();print('mode',rd('mode'));key(Keys.KEY_START);run(10)
for _ in range(6): key(Keys.KEY_A)
run(20);shot();perf()
while rd('mode')==2: key(Keys.KEY_A)
print('vi tri',rd('px'),rd('py'));go('trong',1,5,200);key(Keys.KEY_UP,3);key(Keys.KEY_A);run(10);print('bep: mode',rd('mode'));shot();key(Keys.KEY_B);go('trong',7,11,300);print('ra san: khu',rd('zone'));go('nha',39,11,900);go('lang',41,11,1400);shot();print('sau khi cham ban do',rd('px'),rd('py'))
key(Keys.KEY_UP,8);key(Keys.KEY_A);run(100);shot();print('mode',rd('mode'))
while rd('mode')==2: key(Keys.KEY_A)
go('lang',0,20,1600);print('ve nha: khu',rd('zone'),rd('px'),rd('py'));go('nha',3,14,700);key(Keys.KEY_UP,3);print(rd('px'),rd('py'));key(Keys.KEY_A);run(40);tap(8+24*6+10,155);key(Keys.KEY_A);run(40);tap(8+24+10,155);key(Keys.KEY_A);run(40);shot();perf()
key(Keys.KEY_X);run(6);shot();key(Keys.KEY_B);key(Keys.KEY_START);run(6);shot();print('mode',rd('mode'))
print('ms moi khung (max, theo gia lap)',T)
W=Image.new('RGB',(5*270,2*400),'white')
for i,s in enumerate(sh): W.paste(s,(i%5*270,i//5*400))
W.resize((W.width*2,W.height*2),0).save('build/emu.png')
key(Keys.KEY_B)
# đi một vòng để đo chỗ nặng nhất, và nghe thử nhạc
T.clear()
for z,c in(('nha',(14,3)),('nha',(14,13)),('nha',(39,11)),('lang',(30,26)),('lang',(41,10)),('lang',(10,17)),('lang',(0,20))):
    go(z,*c,0);perf(150)
print('di vong, ms lon nhat moi doan',T,'(co 33 ms moi khung)')
print('so khung game/giay:',end=' ');a=rd('frame');run(600);print((rd('frame')-a)/10)
