# Trường Mây: chạy release/truong-may.nds trên giả lập DeSmuME (pip install py-desmume), sau build-tan.sh. Ảnh ở build/tan/emu.png
import os;os.environ['SDL_VIDEODRIVER']='dummy';os.environ['SDL_AUDIODRIVER']='dummy'
from desmume.emulator import DeSmuME
from desmume.controls import Keys,keymask
from PIL import Image
import subprocess
e=DeSmuME();e.open('release/truong-may.nds')
sy={l.split()[2]:int(l.split()[0],16) for l in subprocess.getoutput('llvm-nm build/tan/arm9.elf').split('\n') if len(l.split())==3}
rd=lambda n:e.memory.unsigned.read_long(sy[n])
sh=[];T=[]
def run(n):
    for _ in range(n): e.cycle(False)
def shot(): sh.append(e.screenshot().convert('RGB'))
def key(k,n=5):
    e.input.keypad_add_key(keymask(k));run(n);e.input.keypad_rm_key(keymask(k));run(5)
def tap(x,y):  # cảm ứng của libnds trên DeSmuME đọc lệch +1 điểm mỗi chiều
    e.input.touch_set_pos(max(0,x-1),max(0,y-1));run(6);e.input.touch_release();run(6)
ZN={'ben':(8,50,5),'san':(8,50,3),'rung':(12,55,4),'hang':(16,55,4)}
def go(z,cx,cy,n=500):
    ox,oy,m=ZN[z];tap(ox+cx*m+m//2,oy+cy*m+m//2);run(n)
def perf(n=60):
    m=0
    for _ in range(n): run(2);m=max(m,rd('dbgTicks'))
    T.append(round(m/131.072,1))
def skip():
    for _ in range(40):
        if rd('mode')!=3: break
        key(Keys.KEY_A)
run(120);shot();key(Keys.KEY_A);run(20);shot();key(Keys.KEY_A);run(60);shot();print('mode',rd('mode'),'(3 la loi thoai)')
skip();perf();shot();print('ben may: khu',rd('zone'),rd('px'),rd('py'))
go('ben',11,0,500);print('len san truong: khu',rd('zone'));assert rd('zone')==1
go('san',20,13,400);key(Keys.KEY_UP,3);key(Keys.KEY_A);run(60);shot();print('gap thay: mode',rd('mode'));skip();run(10);perf();shot()
for c in((13,12),(7,13),(32,13),(23,22)): go('san',*c,0);perf(120)
# nhảy cóc để đo chỗ nặng: cho sẵn hai phép và nhà Quy (ghi thẳng vào bộ nhớ), rồi đi bộ sang rừng trúc, vào hang, gọi nắng
S=sy['S'];wb=e.memory.write_byte
wb(S+7,10);wb(S+8,2);wb(S+10,3);run(5)       # quest=Q_CAVE, house=Quy, spells=mưa+nắng
go('san',39,15,500);print('rung truc: khu',rd('zone'));assert rd('zone')==5;perf(120);shot()
go('rung',20,3,500);print('hang: khu',rd('zone'));assert rd('zone')==6;perf(120);shot()
go('hang',7,14,300);key(Keys.KEY_UP,3);key(Keys.KEY_R);key(Keys.KEY_X);perf(40);shot();print('den da:',e.memory.unsigned.read_byte(S+13))
go('hang',12,12,300);perf(120)
e.memory.write_long(sy['mode'],7);run(4)      # màn vẽ bùa: màn dưới vẽ lại mỗi khung
e.input.touch_set_pos(63,103);perf(30);e.input.touch_set_pos(80,84);perf(30);shot();e.input.touch_release();run(4);print('ve bua: runeP',rd('runeP'))
# đời sống ở trường: sổ tay, cửa hàng, khuấy nồi, câu hỏi (ép thẳng mode; 11 QUIZ, 12 STIR, 13 SHOP, 15 BOOK)
wb(S+7,12);wb(S+10,7);wb(S+11,9);wb(S+12,9);e.memory.write_long(sy['mode'],15);run(6);perf(20);shot()
for _ in range(3): key(Keys.KEY_R);perf(10)
shot();e.memory.write_long(sy['mode'],13);run(6);perf(20);key(Keys.KEY_RIGHT);perf(20);shot()
e.memory.write_long(sy['quizCur'],sy['suQ']);e.memory.write_long(sy['mode'],11);run(6);perf(20);shot()
e.memory.write_long(sy['stirHit'],0);e.memory.write_long(sy['mode'],12);run(4);perf(60);shot();e.memory.write_long(sy['mode'],2);run(10);perf(30)
# chương 5: cho sẵn 6 phép, ba dấu ấn, thầy đã gọi (ch=5, cq=2); đi bộ ra giếng mây, xuống hang Long là hang nhiều đồ vật nhất
go('hang',12,19,400);print('ra rung truc: khu',rd('zone'));assert rd('zone')==5
go('rung',0,10,600);print('ve san truong: khu',rd('zone'));assert rd('zone')==1
wb(S+10,63);wb(S+108,5);wb(S+109,2);wb(S+15,100)
for c in range(3): e.memory.write_short(S+98+c*2,0x8000)
go('san',32,13,500);key(Keys.KEY_UP,3);key(Keys.KEY_A);run(40);shot();skip();run(40);print('hang Long: khu',rd('zone'));assert rd('zone')==15;perf(60);shot()
ZN['hlong']=(32,56,3)
go('hlong',5,22,200);key(Keys.KEY_UP,3)
for _ in range(6): key(Keys.KEY_R);key(Keys.KEY_X);perf(15)      # thử lần lượt các phép lên tinh linh lửa
skip();shot();print('trang thai hang Long: %04x'%e.memory.unsigned.read_short(S+104))
go('hlong',18,18,300);perf(60);go('hlong',12,16,300);perf(60);shot()
e.memory.write_long(sy['mode'],10);run(4);perf(20);shot();e.memory.write_long(sy['mode'],2);run(10)    # tấm bìa chương (màn END)
print('mode cuoi',rd('mode'))
print('ms moi khung, lon nhat moi doan',T,'(co 33 ms moi khung)')
print('so khung game/giay:',end=' ');a=rd('frame');run(600);print((rd('frame')-a)/10)
W=Image.new('RGB',(len(sh)*270,400),'white')
for i,s in enumerate(sh): W.paste(s,(i*270,0))
W.resize((W.width*2,W.height*2),0).save('build/tan/emu.png')
