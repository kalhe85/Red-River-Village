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
def tap(x,y):
    e.input.touch_set_pos(x,y);run(6);e.input.touch_release();run(6)
T=[]
def perf(n=60):
    m=0
    for _ in range(n): run(2);m=max(m,rd('dbgTicks'))
    T.append(round(m/131.072*4/4,1)); 
run(120);shot();tap(128,55);run(60);shot();print('mode',rd('mode'))
for _ in range(6): key(Keys.KEY_A)
run(20);shot();perf()
print('vi tri',rd('px'),rd('py'));tap(8+31*3+1,50+10*3+1);run(500);shot();print('sau khi cham ban do',rd('px'),rd('py'))
key(Keys.KEY_UP,8);key(Keys.KEY_A);run(100);shot();print('mode',rd('mode'))
for _ in range(8): key(Keys.KEY_A)
tap(8+3*3+1,50+14*3+1);run(600);key(Keys.KEY_UP,3);print(rd('px'),rd('py'));key(Keys.KEY_A);run(40);tap(8+24*6+10,155);key(Keys.KEY_A);run(40);tap(8+24+10,155);key(Keys.KEY_A);run(40);shot();perf()
key(Keys.KEY_X);run(6);shot();key(Keys.KEY_B);key(Keys.KEY_START);run(6);shot();print('mode',rd('mode'))
print('ms moi khung (max, theo gia lap)',T)
W=Image.new('RGB',(4*270,2*400),'white')
for i,s in enumerate(sh): W.paste(s,(i%4*270,i//4*400))
W.resize((W.width*2,W.height*2),0).save('build/emu.png')
key(Keys.KEY_B)
# đi một vòng để đo chỗ nặng nhất, và nghe thử nhạc
T.clear()
for c in((37,11),(30,26),(5,27),(14,3),(14,13)):
    tap(8+c[0]*3+1,50+c[1]*3+1);perf(150)
print('di vong, ms lon nhat moi doan',T,'(co 33 ms moi khung)')
print('so khung game/giay:',end=' ');a=rd('frame');run(600);print((rd('frame')-a)/10)
