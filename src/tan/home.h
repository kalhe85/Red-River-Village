/* Trường Mây - giai đoạn 8: đồ trang trí gian nhà sàn (mua ở chợ chân núi, tab "Đồ nhà") và hòm góp tiền đắp đê ở sân trường.
   S.deco: bit món đã mua (mua rồi thì bày luôn trong phòng). S.gdn: số lần góp 50đ vào hòm (tối đa 200). Mã lưu TM5 */
typedef struct{const char*name;s16 sp;u16 price;u8 x,y,w,wall;const char*desc;}Deco;   /* (x,y): ô trong phòng; w: số ô ngang; wall: treo tường (không chắn lối) */
static const Deco deco[]={
 {"Chiếu hoa",SP_D_CHIEU,40,6,9,2,2,"Chiếu cói dệt hoa, trải ra là thơm mùi cói mới. Vùng Nga Sơn xứ Thanh nổi tiếng nghề dệt chiếu."},
 {"Đèn lồng giấy",SP_D_DENLONG,60,5,2,1,1,"Đèn lồng khung tre, dán giấy đỏ. Đêm rằm ở phố cổ Hội An, nhà nào cũng treo đèn lồng."},
 {"Rèm trúc",SP_D_REM,70,7,2,1,1,"Rèm kết từ những đốt trúc nhỏ. Gió qua, rèm khua lách cách, mát cả gian nhà."},
 {"Tranh Đông Hồ",SP_D_TRANH,80,6,2,1,1,"Tranh đàn gà mẹ con, in từ ván gỗ khắc trên giấy điệp ở làng Đông Hồ. Màu lấy từ cây cỏ và vỏ sò."},
 {"Chậu quất",SP_D_QUAT,90,1,6,1,0,"Cây quất sai quả vàng. Ngày Tết nhà nào cũng thích một chậu quất, mong cả năm sung túc."},
 {"Diều sáo",SP_D_DIEU,100,11,2,1,1,"Cánh diều cong cõng mấy ống sáo trúc. Gió lên là sáo kêu vi vu khắp cánh đồng."},
 {"Câu đối đỏ",SP_D_CAUDOI,110,10,2,1,1,"Đôi câu đối viết trên giấy đỏ, treo hai bên cho cân. Chữ đẹp là niềm tự hào của cả nhà."},
 {"Giá sách tre",SP_SHELF,120,2,3,2,0,"Giá sách bằng tre, xếp đầy truyện xưa cụ Thư cho mượn. Thơm mùi giấy dó."},
 {"Bình gốm men lam",SP_D_BINH,150,1,10,1,0,"Bình gốm vẽ men lam của làng Bát Tràng bên sông Hồng. Làng làm gốm đã mấy trăm năm."},
 {"Đàn bầu",SP_D_DANBAU,180,13,9,2,0,"Đàn bầu chỉ có một dây mà gảy được mọi cung bậc. Tiếng đàn nghe như giọng người hát."},
 {"Tượng nghê gỗ",SP_D_NGHEGO,200,14,6,1,0,"Nghê là con vật canh cổng của người Việt, nửa giống sư tử, nửa giống chó. Đình chùa nào cũng có nghê."},
 {"Đèn kéo quân",SP_D_KEOQUAN,250,14,10,1,0,"Thắp nến lên, hơi nóng làm tán giấy quay, bóng người ngựa chạy vòng quanh. Đồ chơi Trung thu ngày xưa."}};
enum{NDECO=sizeof deco/sizeof deco[0]};
static int decoHas(int k){return S.deco>>k&1;}
typedef char chkDeco[NDECO==NDECO_?1:-1];
static int ndeco(void){int n=0;for(int k=0;k<NDECO;k++)n+=S.deco>>k&1;return n;}
/* món ở ô (cx,cy) trong phòng; đồ hai ô thì ô neo là ô bên phải. wallOnly: chỉ tìm đồ treo tường ở cột cx */
static int decoAt(int cx,int cy,int wallOnly){for(int k=0;k<NDECO;k++)if(S.deco>>k&1){const Deco*d=&deco[k];
    if(wallOnly?(d->wall==1&&cx==d->x):(d->wall!=1&&cy==d->y&&cx<=d->x&&cx>d->x-d->w))return k;}return -1;}
static int decoSolid(int cx,int cy){int k=decoAt(cx,cy,0);return k>=0&&!deco[k].wall;}
static void decoDraw(void){for(int k=0;k<NDECO;k++)if(S.deco>>k&1){const Deco*d=&deco[k];int x=d->x*16+(d->w==2?0:8);
    if(d->wall==1)push(d->sp,x,2*16+12,0,1);else push(d->sp,x,d->y*16+14,0,d->wall?2:d->y*16+14);}}
static int decoAct(int cx,int cy){int k=decoAt(cx,cy,0);if(k<0&&dir==1&&cy<=2)k=decoAt(cx,cy,1);if(k<0)k=decoAt(px>>4,(py-2)>>4,0);   /* đứng trên chiếu cũng xem được chiếu */
  if(k<0)return 0;dialog(deco[k].name,deco[k].desc,A_NONE);return 1;}
static void decoBuy(int k){if(S.money<deco[k].price){sfx(SFX_BAD);return;}S.money-=deco[k].price;S.deco|=1<<k;sfx(SFX_COIN);
  sbeg();sadd("Đã mang ");sadd(deco[k].name);sadd(" về gian nhà sàn (");snum(ndeco());sadd("/");snum(NDECO);sadd(").");say_(sb);if(ndeco()==NDECO)pts(20);}
/* ------------------------------------------------------------ hòm góp đắp đê: 50đ một lần, nhà thêm 3 điểm; tới mốc thì có thư từ làng */
static const char*const donIt[3]={"Góp 50đ","Góp 200đ","Thôi"};
static const u8 donAt[4]={4,10,20,40};
static const char*const donMail[4]={
 "Có thư của bác Trưởng thôn Làng Ven Đê:|“Nhờ tiền các cháu góp, làng mua được tre, đóng cọc kè đoạn đê đầu làng. Cả làng cảm ơn Trường Mây!”",
 "Có thư của bác Trưởng thôn:|“Làng vừa trồng xong một hàng tre chắn sóng dọc chân đê. Tre giữ đất, giữ làng.”|“Các cụ bảo: của ít lòng nhiều.”",
 "Có thư của bác Trưởng thôn:|“Đoạn đê xung yếu đã đắp cao thêm ba gang tay. Mùa nước năm nay làng ngủ yên rồi.”|“Một cây làm chẳng nên non, ba cây chụm lại nên hòn núi cao!”",
 "Có thư của cả làng:|“Làng dựng một tấm bia nhỏ trên đê, khắc dòng chữ: Học trò Trường Mây góp sức giữ đê.”|“Bao giờ về, các cháu ra xem nhé!”"};
static void donOpen(void){
  if(S.quest!=Q_DONE){dialog("Hòm góp đắp đê","Một cái hòm gỗ sơn đỏ. Thầy Tùng đặt ở đây để cả trường góp tiền giúp các làng ven sông đắp đê.",A_NONE);return;}
  mode=DONATE;sel=0;botDirty=1;sfx(SFX_MOVE);}
static void donPick(int r){mode=PLAY;aGuard=6;if(r>1)return;int n=r?4:1;
  if(S.money<n*50){sfx(SFX_BAD);say_("Chưa đủ tiền. Để dành thêm rồi góp sau nhé.");return;}
  if(S.gdn>=200){say_("Hòm đầy rồi! Thầy Tùng sẽ gửi về làng. Cảm ơn tấm lòng của con.");return;}
  int g0=S.gdn;S.money-=n*50;S.gdn=S.gdn+n>200?200:S.gdn+n;pts(3*n);sfx(SFX_COIN);
  for(int m=0;m<4;m++)if(g0<donAt[m]&&S.gdn>=donAt[m]){pts(10);sfx(SFX_WIN);dialog("Thư từ làng",donMail[m],A_NONE);save();return;}
  sbeg();sadd("Đã góp ");snum(n*50);sadd("đ đắp đê. Nhà thêm ");snum(3*n);sadd(" điểm. Tổng đã góp: ");snum(S.gdn*50);sadd("đ.");say_(sb);}
