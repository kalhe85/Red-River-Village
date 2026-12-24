/* Trường Mây - nội dung thêm (giai đoạn 6): sáu phép học ở lớp Bùa chú (6..11), 30 bí mật núi Tản, 30 việc nhờ.
   Chỗ của bí mật và việc nhờ là bảng marks do tools/zones.py tự xếp (loại 0..29: bí mật; 100 + người*3 + việc: việc nhờ).
   Tất cả chỉ mở khi đã xong chương 1 (S.quest==Q_DONE). */
enum{DF_DOM=1,DF_HAC=2,DF_RU=4,DF_SAM=8,DF_ONG=16};   /* S.dayf: việc mỗi ngày một lần của các phép mới */
static const Node*markAt(int cx,int cy,int lo,int hi){for(int i=0;i<NMARK;i++){const Node*m=&marks[i];if(m->z==zone&&m->x==cx&&m->y==cy&&m->k>=lo&&m->k<hi)return m;}return 0;}
static void reward(int rk,int rn){if(rk==255)S.money=S.money+rn>9999?9999:S.money+rn;else give(rk,rn);}
static void sayReward(int rk,int rn){sadd("Được ");snum(rn);if(rk==255)sadd("đ");else{sadd(" ");sadd(item[rk].name);}sadd(".");}
/* ------------------------------------------------------------ bí mật núi Tản: đứng cạnh, quay mặt vào, dùng đúng phép */
typedef struct{u8 sp;const char*name,*see,*open;u8 rk,rn;}Secret;   /* rk 255: thưởng rn đồng */
static const Secret secret[]={
 {0,"Chậu sen cạn","Một cái chậu đá cạn khô. Dưới đáy còn mấy hạt sen đen bóng.","Mưa rơi đầy chậu. Hạt sen nứt vỏ, nhú mầm xanh! Hạt sen ngủ được cả trăm năm, gặp nước là thức dậy.",I_HATDEN,2},
 {0,"Đàn cóc đá","Mấy con cóc đá ngồi ngửa mặt lên trời, như đang chờ gì đó.","Mưa vừa rơi, có tiếng “ộp ộp” vọng ra! Người xưa đúc hình cóc trên trống đồng để cầu mưa. Con cóc là cậu ông Trời mà.",255,15},
 {1,"Nia thóc ẩm","Ai phơi nia thóc rồi quên. Thóc còn ẩm, sắp mốc đến nơi.","Nắng lên, thóc khô giòn. Ở quê, được nắng là cả nhà ra sân phơi thóc. Thóc khô mới để dành được cả năm.",I_HATSAO,3},
 {1,"Đồng hồ bóng nắng","Một cọc đá cắm giữa vòng tròn khắc vạch. Trời râm, chẳng thấy gì.","Nắng chiếu, bóng cọc chỉ đúng một vạch. Người xưa xem bóng nắng để biết giờ. Giờ Ngọ là giữa trưa, bóng ngắn nhất.",255,15},
 {2,"Chuông gió trúc","Mấy ống trúc treo trên cành, đứng im lìm.","Gió thổi, ống trúc gõ vào nhau lách cách vui tai. Tre trúc rỗng ruột nên kêu vang. Sáo, khèn, đàn tơ-rưng đều làm từ tre trúc.",I_LASAO,3},
 {2,"Cánh diều mắc cạn","Một cánh diều sáo mắc trên mỏm đá, dây rối tung.","Gió nâng diều bay lên, sáo diều kêu vi vu. Chiều hè lộng gió, trẻ làng hay ra đê thả diều sáo.",255,15},
 {3,"Hạt gấc khô","Một hạt gấc dẹt, đen, trông như con rùa tí hon nằm trong kẽ đá.","Mầm nhú lên, dây gấc leo vun vút. Quả gấc chín đỏ để nấu xôi gấc ngày Tết. Màu đỏ là màu may mắn.",I_HATDEN,2},
 {3,"Gốc đa con","Một cái gốc cây khô, tưởng đã chết từ lâu.","Chồi non bật ra tua tủa. Đầu làng nào cũng có cây đa. Cây đa, bến nước, sân đình là ba thứ làm nên làng quê.",255,15},
 {4,"Khánh đá","Một phiến đá mỏng hình nửa vầng trăng treo trên giá gỗ.","Tiếng chuông ngân, phiến đá ngân theo trong vắt. Đó là cái khánh. Người Việt xưa còn ghép nhiều thanh đá thành đàn đá.",255,20},
 {4,"Nhũ đá biết hát","Một dãy nhũ đá, cái dài cái ngắn, rủ từ trần hang xuống.","Chuông rung, mỗi nhũ đá vọng lại một tiếng, cao thấp như bài nhạc. Nước nhỏ hàng nghìn năm mới thành một nhũ đá.",I_NGOC,1},
 {5,"Bờ đất lở","Bờ suối bị nước xói lở mất một mảng.","Đất đắp lại, bờ vững ngay. Dân mình đắp đê suốt nghìn năm như thế, mỗi người một sọt đất, giữ cho làng khỏi lụt.",255,15},
 {5,"Tổ mối","Một ụ đất cao, lỗ chỗ, bị sạt mất một bên.","Đắp lại xong, đàn mối bò ra như cảm ơn. Mối xây tổ bằng đất, có cả đường thông gió. Con vật bé mà khéo.",I_HATSAO,3},
 {6,"Chữ khắc chân bia","Chân bia có hàng chữ mờ, mắt thường không đọc nổi.","Đom đóm đậu kín, chữ hiện ra: “Uống nước nhớ nguồn.” Uống ngụm nước thì nhớ nơi nước chảy ra: phải biết ơn người đi trước.",255,20},
 {6,"Vách đá khắc hình","Vách đá có những nét khắc mờ mờ.","Đom đóm soi rõ: hình thuyền, chim, người múa. Giống hệt hoa văn trên trống đồng Đông Sơn, quý vật của người Việt cổ.",255,20},
 {6,"Thẻ tre cũ","Một thẻ tre khắc chữ kẹt dưới ván cầu, tối quá không đọc được.","Dưới ánh đom đóm, đọc được: “Qua sông nhớ ơn người chở đò.” Chắc học trò ngày xưa viết tặng ông lái đò.",I_HATDEN,2},
 {7,"Ngọn đa cao","Trên ngọn cây cao tít có vật gì lấp lánh, với không tới.","Hạc bay lên, ngậm xuống một viên ngọc sương! Hạc là chim của người hiền, tượng trưng cho sống lâu.",I_NGOC,1},
 {7,"Tổ chim đầu thác","Trên mỏm đá cao có một tổ chim cũ, trong tổ có gì đó.","Hạc mang xuống một nắm hạt giống quý. Chim ăn quả rồi thả hạt khắp rừng: chim chính là người trồng rừng.",I_HATSAM,2},
 {7,"Nón lá trên mái","Chiếc nón lá của ai bị gió thổi mắc trên mái lều chợ.","Hạc gắp nón xuống. Nón làm từ lá cọ, khâu trên khung tre, che được cả nắng lẫn mưa. Cô Mận gửi tiền cảm ơn!",255,20},
 {8,"Hũ sành","Chỗ đất này hơi gồ lên. Hình như có gì bên dưới.","Đất nói: có cái hũ tròn. Trong hũ là tiền xu cổ, có lỗ vuông ở giữa! Ngày xưa người ta xâu tiền thành chuỗi cho dễ mang.",255,30},
 {8,"Măng ngủ","Lá trúc rụng dày. Dưới lớp lá có gì đang cựa mình.","Đất thì thầm: có mầm. Gạt lá ra là một búp măng mập. “Tre già măng mọc”: lớp trước dìu lớp sau lớn lên.",I_LASAO,3},
 {8,"Rìu đá","Mặt đất có một hòn đá lạ nhô lên, không giống đá núi.","Đất nói: đào lên đi. Một chiếc rìu đá mài nhẵn! Người xưa chưa có sắt, phải mài đá làm rìu. Ông bà mình ở đất này lâu lắm rồi.",255,20},
 {9,"Bọng ong","Trong hốc cây có tiếng vo ve khe khẽ.","Đàn ong dẫn tới bọng mật vàng óng. Ong đi hút mật thì giúp hoa kết quả. Không có ong, vườn chẳng có trái.",I_TRA,1},
 {9,"Khóm hoa rừng","Một khóm hoa dại nở lặng lẽ, chưa con ong nào ghé.","Ong tới chui vào từng bông. Hoa kết hạt ngay: hạt hoa đèn rừng đấy! Hoa cần ong, ong cần hoa.",I_HATDEN,3},
 {9,"Vại sành úp","Một cái vại sành úp ngược bên gốc cây.","Ong bay quanh vại: bên trong còn sáp ong thơm. Sáp ong để làm nến, và để vẽ hoa văn lên vải rồi nhuộm chàm.",255,20},
 {10,"Tảng đá trứng","Một tảng đá tròn như quả trứng. Gõ vào nghe rỗng.","Sấm rền, đá nứt đôi, bên trong lấp lánh! Truyện kể mẹ Âu Cơ sinh bọc trăm trứng, nở ra trăm người con.",I_NGOC,1},
 {10,"Trống đá","Một phiến đá phẳng, mặt khắc ngôi sao nhiều cánh.","Sấm vang, mặt đá rung như trống. Ngôi sao giữa mặt trống đồng là mặt trời. Đánh trống đồng là để gọi mưa, mở hội.",255,20},
 {10,"Hang ếch","Một khe đá hẹp bị đá lấp kín. Bên trong có tiếng động.","Sấm làm đá lăn ra, đàn ếch nhảy ùa xuống suối. Sấm đầu mùa là lúc ếch nhái thức dậy, nhà nông vào vụ mới.",I_HATSAO,3},
 {11,"Tổ chim sẻ","Bầy chim non kêu chiêm chiếp mãi, không chịu ngủ.","Nghe hát ru, chúng rúc vào nhau ngủ ngoan. “Con cò bay lả bay la...” Bà ru cháu bằng những câu ca dao như thế.",255,15},
 {11,"Chú mèo chợ","Con mèo mướp nằm giữ khư khư một cái giỏ, gừ gừ.","Nghe ru, mèo lim dim rồi nhường giỏ: trong có bánh cốm! Mười hai con giáp của người Việt có con Mèo.",I_COM,1},
 {11,"Cú mèo con","Một chú cú con lạc mẹ, mắt tròn xoe, kêu mãi.","Câu hát ru làm nó yên. Cú mẹ bay về, thả xuống một viên ngọc sương cảm ơn. Cú bắt chuột giúp nhà nông đấy.",I_NGOC,1}};
enum{NSEC=sizeof secret/sizeof secret[0]};
static int secGot(int i){return S.sec[i>>4]>>(i&15)&1;}
static int nsec(void){int n=0;for(int i=0;i<NSEC;i++)n+=secGot(i);return n;}
static int secLeft(void){int n=0;for(int i=0;i<NMARK;i++)if(marks[i].z==zone&&marks[i].k<NSEC&&!secGot(marks[i].k))n++;return n;}
static int secShow;   /* ngày đã dùng Nghe đất: hôm ấy bản đồ nhỏ hiện các dấu phép chưa mở */
/* ------------------------------------------------------------ việc nhờ: mỗi người ba việc, xong việc này hôm sau mới có việc kế */
enum{E_GIVE,E_SPOT,E_CAST,E_TELL};   /* mang đồ (a = món, b = số); tìm ở chỗ đánh dấu; dùng phép a ở chỗ đánh dấu; hỏi người a */
enum{ER_N=3,ER_ON=4,ER_MID=8};       /* S.er[người]: 2 bit số việc đã xong, đang nhận việc, đã làm xong phần giữa */
typedef struct{u8 type,a,b;const char*brief,*ask,*mid,*done;}Errand;
static const Errand errand[NPP][3]={
 {{E_SPOT,0,0,"Tìm gầu tre ở chợ chân núi","Ông để quên cái gầu tre ở chợ chân núi rồi. Không có gầu thì không tát được nước đọng trong đò.|Cháu xuống chợ tìm giúp ông nhé. Chỗ nào lấp lánh là nó đấy.",
   "Một cái gầu đan bằng tre, phết nhựa cây cho kín nước. Đúng gầu của ông Bảy rồi!","Đúng cái gầu của ông! Cảm ơn cháu.|Ngày xưa hạn hán, cả làng ra đồng tát nước bằng gầu sòng, gầu dai, vừa tát vừa hát cho quên mệt."},
  {E_GIVE,I_TRA,1,"Mang cho ông Bảy 1 trà cỏ sao","Mấy hôm nay trở gió, ông hay ho. Cháu có trà cỏ sao không?|Học lớp Bào chế của bà Mơ rồi thì nấu cho ông một chén nhé.","",
   "Ấm cả bụng! Cháu ngoan quá.|Các cụ dạy: “Kính già, già để tuổi cho.” Thương người già thì mình cũng được sống lâu, khỏe mạnh."},
  {E_CAST,2,0,"Gọi gió cho buồm đò ở bến mây","Hôm nay đứng gió, buồm đò mây xẹp lép. Ông phải chở thư xuống núi cho kịp.|Cháu ra chỗ cọc buồm ở bến mây, gọi một cơn gió giúp ông.",
   "Gió nổi lên. Cánh buồm nâu căng phồng như ngực con chim!","Buồm căng rồi, đò đi vèo vèo. Cảm ơn cháu.|“Thuận buồm xuôi gió” là lời chúc người đi xa mọi việc suôn sẻ đấy."}},
 {{E_TELL,N_MO,0,"Hỏi bà Mơ về nồi thuốc ho","Trời trở lạnh, mấy trò bị ho. Thầy nhờ bà Mơ nấu thuốc từ hôm qua.|Con xuống phòng thuốc hỏi bà giúp thầy: thuốc đã được chưa?",
   "Cháu về thưa với thầy Tùng: thuốc ho nấu từ quất và mật ong, chiều nay là được. Bà sẽ mang lên tận lớp.","Tốt quá. Cảm ơn con đã chạy giúp thầy.|Quất hấp mật ong là bài thuốc ho của các bà, các mẹ. Ngọt, thơm, trẻ con uống được."},
  {E_CAST,1,0,"Gọi nắng thắp đèn đá ở sân trường","Cây đèn đá góc sân trường tắt mất rồi. Tối đến học trò đi hay vấp.|Con ra tìm cây đèn ấy, gọi nắng thắp lại giúp thầy.",
   "Nắng gom lại trong lòng đèn đá. Đèn sáng lên, ấm áp.","Sáng rồi! Cảm ơn con.|Đình chùa xưa hay đặt đèn đá ngoài sân. Thắp một ngọn đèn là để người sau có lối đi."},
  {E_SPOT,0,0,"Xem cột mốc đá trên đỉnh núi","Sau trận gió hôm qua, thầy lo cột mốc đá trên đỉnh núi bị đổ.|Con lên đỉnh núi xem giúp thầy. Lối lên ở phía bắc xóm nhà sàn.",
   "Cột mốc đá vẫn đứng vững. Trên cột khắc: “Núi cao bởi có đất bồi.”","Còn vững à? Thầy yên tâm rồi.|Câu ấy còn vế sau: “Núi chê đất thấp, núi ngồi ở đâu?” Người giỏi là nhờ nhiều người nâng đỡ."}},
 {{E_GIVE,I_COM,1,"Mang cho Sim 1 bánh cốm","Mình thèm bánh cốm quá mà tiêu hết tiền rồi.|Bạn có cái nào không? Cô Mận ở chợ chân núi có bán đấy.","",
   "Bánh cốm! Mình bẻ đôi, mỗi đứa một nửa nhé.|Mẹ mình bảo: “Một miếng khi đói bằng một gói khi no.” Cảm ơn bạn nhiều!"},
  {E_SPOT,0,0,"Tìm bút lông của Sim ở rừng trúc","Chết rồi, mình đánh rơi cây bút lông ở rừng trúc sương!|Không có bút thì mai không vẽ bùa được. Bạn tìm giúp mình với.",
   "Cây bút lông nằm dưới gốc trúc. Cán bút cũng làm bằng trúc. Của Sim đây rồi.","Bút của mình! May quá.|Học trò xưa có bốn thứ quý: bút, mực, giấy, nghiên. Mất bút như thợ cày mất trâu vậy."},
  {E_CAST,6,0,"Thắp đom đóm ở hiên nhà Sim","Tối mình muốn ngồi hiên đọc sách mà tối quá.|Bạn học phép Thắp đom đóm rồi nhỉ? Ra chỗ hiên ở xóm nhà sàn gọi giúp mình một đàn.",
   "Đom đóm bay về đậu kín mái hiên, sáng như một chùm đèn nhỏ.","Sáng quá! Đọc được cả chữ nhỏ.|Trạng Mạc Đĩnh Chi hồi bé nhà nghèo, cũng bắt đom đóm bỏ vào vỏ trứng làm đèn học đấy."}},
 {{E_GIVE,I_HOADEN,2,"Mang cho cô Vân 2 hoa đèn","Cô sắp hết mực vẽ bùa. Mực của trường mình pha từ hoa đèn.|Con trồng được hoa đèn thì mang cho cô hai bông nhé.","",
   "Hoa tươi quá, mực sẽ sáng lắm. Cảm ơn con.|Tranh Đông Hồ cũng dùng màu từ cây cỏ: đỏ từ sỏi son, vàng từ hoa hòe, đen từ than lá tre."},
  {E_TELL,N_THU,0,"Hỏi cụ Thư mượn sách bùa cổ","Cô cần xem lại cuốn sách bùa cổ. Cuốn ấy cụ Thư giữ ở thư viện.|Con sang hỏi mượn cụ giúp cô nhé.",
   "Sách bùa cổ à? Cụ nhớ, nó nằm ở giá thứ ba. Cháu về thưa cô Vân: chiều cụ mang sang. Sách quý, cụ phải tự tay đưa.","Cụ Thư cẩn thận thật. Cảm ơn con.|Sách xưa in trên giấy dó, làm từ vỏ cây dó. Giấy dó mỏng mà bền, để mấy trăm năm không mục."},
  {E_CAST,4,0,"Rung chuông ở gác chuông sân trường","Cái chuông báo giờ học ở sân trường bị kẹt, gõ không kêu.|Con ra chỗ gác chuông, dùng phép Rung chuông đánh thức nó giúp cô.",
   "Boong! Chuông trường ngân vang. Cả đàn chim sẻ bay lên.","Cô nghe thấy rồi, vang tận giảng đường.|Chuông chùa, trống đình, mõ làng: ngày xưa làng nào cũng dùng tiếng để gọi nhau."}},
 {{E_CAST,0,0,"Gọi mưa cho luống ngải cứu","Luống ngải cứu cuối vườn thuốc khô cả đất, mà thầy đang dở tay.|Con ra đó gọi một trận mưa nhỏ giúp thầy.",
   "Mưa rơi nhè nhẹ. Lá ngải cứu ngẩng lên, xanh mướt.","Cây tươi lại rồi. Cảm ơn con.|Nhà nông có câu: “Nhất nước, nhì phân, tam cần, tứ giống.” Nước là quan trọng nhất."},
  {E_GIVE,I_LASAO,5,"Mang cho thầy Sâm 5 lá cỏ sao","Thầy đang làm sách ép lá cho học trò lớp dưới, còn thiếu lá cỏ sao.|Con hái được thì cho thầy xin năm lá.","",
   "Lá đẹp, đủ cả gân. Cảm ơn con.|Ép lá vào sách, ghi tên, ghi công dụng. Biết tên cây cỏ quanh mình là bài học đầu của người làm thuốc."},
  {E_CAST,9,0,"Gọi ong cho giàn bầu thầy Sâm","Giàn bầu của thầy ra đầy hoa mà chẳng đậu quả nào. Thiếu ong rồi.|Con ra chỗ giàn bầu ở xóm nhà sàn, gọi ong tới giúp thầy.",
   "Đàn ong bay tới, chui vào từng bông hoa bầu trắng.","Thế là sắp có bầu ăn rồi!|“Bầu ơi thương lấy bí cùng, tuy rằng khác giống nhưng chung một giàn.” Câu ấy dạy mình thương nhau."}},
 {{E_SPOT,0,0,"Xem que đo mực nước ở bến mây","Anh cắm một cái que đo mực nước ở bến mây để theo dõi con sông.|Em ra xem giúp anh nước đã lên tới vạch nào rồi.",
   "Que tre khắc vạch. Nước đang ở vạch thứ ba, cao hơn dấu bùn hôm trước một đốt tay.","Vạch thứ ba à? Lên nhanh thật. Cảm ơn em.|Người giữ đê ngày xưa cũng cắm cọc đo nước như thế, rồi đánh trống báo cả làng."},
  {E_TELL,N_BAY,0,"Hỏi ông Bảy năm nào nước to nhất","Anh muốn biết năm nào nước sông lên to nhất. Sách không ghi.|Ông Bảy chở đò ba chục năm, chắc ông nhớ. Em hỏi giúp anh nhé.",
   "Năm nước to nhất à? Hồi ông còn trẻ, nước lên tới mái đình. Cả làng chạy lên đê, không mất một ai, vì biết gọi nhau.","Tới mái đình cơ à... Mà không mất một ai.|Có lẽ giữ làng không phải nhờ phép lớn, mà nhờ mọi người gọi nhau, em nhỉ."},
  {E_CAST,8,0,"Nghe đất ở bờ đất thác Bạc","Bờ đất chắn nước ở thác Bạc có chỗ hơi lún. Anh sợ bên dưới có tổ mối.|Em có phép Nghe đất, ra đó nghe giúp anh.",
   "Đất thì thầm: bên dưới rỗng một khoảng, có tổ mối thật. Phải báo người lớn đắp lại.","Có tổ mối thật à? Anh đi báo thầy Tùng ngay.|Các cụ nói: “Tổ mối làm vỡ đê.” Việc nhỏ không lo thì thành họa lớn."}},
 {{E_GIVE,I_LASAO,3,"Mang cho bà Mơ 3 lá cỏ sao","Tủ thuốc của bà hết lá cỏ sao rồi. Trò nào mệt cũng cần một chén trà.|Cháu hái được ba lá thì mang cho bà nhé.","",
   "Lá tươi, thơm lắm. Cảm ơn cháu.|Bà sẽ phơi trong bóng râm. Lá thuốc phơi nắng gắt thì bay hết hương, cháu nhớ nhé."},
  {E_CAST,1,0,"Gọi nắng hong nong thuốc ở sân trường","Bà phơi một nong thuốc ngoài sân trường mà trời cứ âm u.|Cháu ra chỗ nong thuốc, gọi nắng hong giúp bà một lúc.",
   "Nắng hửng lên. Nong thuốc khô dần, thơm mùi vỏ quýt, mùi gừng.","Thuốc khô giòn rồi. Cảm ơn cháu.|Nong, nia, rổ, rá đều đan bằng tre. Nhà quê không thể thiếu cây tre."},
  {E_GIVE,I_CAO,1,"Mang cho bà Mơ 1 cao hoa đèn","Cụ Thư dạo này mất ngủ. Bà muốn biếu cụ một hộp cao hoa đèn mà chưa kịp nấu.|Cháu nấu được thì mang cho bà một hộp nhé.","",
   "Cao sánh, vàng óng. Cháu nấu khéo hơn bà rồi!|“Con hơn cha là nhà có phúc.” Trò giỏi hơn thầy thì thầy mừng lắm."}},
 {{E_SPOT,0,0,"Tìm trang sách bay mất ở sân trường","Cụ đem sách ra sân phơi, gió thổi bay mất một trang.|Cháu ra sân trường tìm giúp cụ. Giấy dó vàng vàng, dễ thấy thôi.",
   "Một trang giấy dó mắc trong bụi cỏ, chữ vẫn còn rõ. Trang sách của cụ Thư đây rồi.","Đúng trang này! Cảm ơn cháu.|Mồng sáu tháng Sáu nắng to, người xưa đem sách và quần áo ra phơi cho khỏi mốc."},
  {E_TELL,N_SAM,0,"Hỏi thầy Sâm tên chiếc lá ép","Cụ thấy một chiếc lá ép trong sách cũ: lá hình tim, mép răng cưa, mùi thơm.|Cháu hỏi thầy Sâm giúp cụ xem là lá gì.",
   "Lá hình tim, mép răng cưa, thơm à? Lá tía tô đấy. Con về thưa với cụ Thư như thế nhé.","Lá tía tô! Thảo nào sách này không bị mọt.|Người xưa kẹp lá thơm vào sách để đuổi mọt. Cái gì cũng có cách của nó."},
  {E_CAST,11,0,"Hát ru cho mèo thư viện ngủ","Con mèo giữ sách của thư viện mấy hôm nay cứ kêu suốt, cụ không đọc được chữ nào.|Cháu ra chỗ nó nằm trong thư viện, hát ru cho nó ngủ giúp cụ.",
   "“À ơi...” Con mèo mướp cuộn tròn, lim dim rồi ngáy khe khẽ.","Yên rồi. Giọng cháu ngọt lắm.|Thư viện xưa hay nuôi mèo để chuột khỏi cắn sách. Mèo là người gác sách đấy."}},
 {{E_GIVE,I_LASAO,4,"Mang cho chú Lộc 4 lá cỏ sao","Bầy nghê trong chuồng lớn biếng ăn mấy hôm nay. Chúng chỉ thèm lá cỏ sao.|Cháu cho chú xin bốn lá nhé.","",
   "Chúng ăn ngon lành kìa. Cảm ơn cháu.|Nuôi con gì cũng phải biết nó thích gì, sợ gì. Thương là phải hiểu."},
  {E_CAST,7,0,"Gọi hạc lấy chuông trên mái chuồng","Con nghê nghịch nhất tha cái chuông đeo cổ ném lên mái chuồng rồi!|Chú trèo không tới. Cháu ra chỗ mái chuồng ở xóm nhà sàn, gọi hạc lấy giúp.",
   "Hạc trắng sà xuống mái, ngậm cái chuông đồng nhỏ thả vào tay cháu.","Cái chuông đây rồi! Cảm ơn cháu, cảm ơn cả hạc.|Trâu bò, chó mèo ở quê hay được đeo chuông, đeo mõ để chủ biết chúng ở đâu."},
  {E_SPOT,0,0,"Tìm vòng cổ nghê ở thác Bạc","Hôm qua chú cho bầy nghê ra thác Bạc uống nước, về thiếu mất một cái vòng cổ.|Cháu ra thác tìm giúp chú. Thác ở phía đông chợ chân núi.",
   "Cái vòng cổ tết bằng dây gai nằm trên bãi sỏi cạnh suối. Của bầy nghê đây rồi.","Đúng nó rồi! Cảm ơn cháu.|Dây gai, dây đay xe lại bền lắm. Ngày xưa lưới đánh cá, võng nằm đều tết bằng dây ấy."}},
 {{E_TELL,N_BAY,0,"Nhắn ông Bảy chở hàng cho cô Mận","Mai cô có chuyến hàng cốm mới từ dưới xuôi lên.|Cháu nhắn ông Bảy ở bến mây giúp cô: sáng mai chở giúp cô một chuyến.",
   "Chuyến hàng của cô Mận à? Được, sáng mai ông chở. Cháu về nhắn cô chuẩn bị đòn gánh.","Ông Bảy nhận lời rồi à? Tốt quá.|“Buôn có bạn, bán có phường.” Làm ăn phải có người giúp nhau, cháu ạ."},
  {E_GIVE,I_HOADEN,3,"Mang cho cô Mận 3 hoa đèn","Sắp rằm, cô muốn kết mấy chùm đèn hoa treo quanh chợ.|Cháu có hoa đèn thì mang cho cô ba bông nhé.","",
   "Đẹp quá! Treo lên là sáng cả góc chợ.|Rằm tháng Tám trẻ con rước đèn ông sao, đèn cá chép. Chợ nào cũng đỏ rực đèn lồng."},
  {E_CAST,3,0,"Gọi mầm cho luống rau ở chợ","Cô gieo luống rau cải sau chợ mà mãi hạt không lên.|Cháu ra chỗ luống rau, dùng phép Gọi mầm giúp cô.",
   "Mầm cải nhú lên, xanh rờn cả luống.","Lên đều tăm tắp! Cảm ơn cháu.|“Tháng Chạp là tháng trồng khoai, tháng Giêng trồng đậu, tháng Hai trồng cà.” Mùa nào thức nấy."}}};
static int erDone(int p){return S.er[p]&ER_N;}
static const Errand*erCur(int p){return S.er[p]&ER_ON?&errand[p][erDone(p)]:0;}
static int nerr(void){int n=0;for(int p=0;p<NPP;p++)n+=erDone(p);return n;}
/* người nào đang có việc giao được: còn việc, hôm nay chưa xong việc nào với người ấy, và đã biết phép cần dùng */
static int erOffer(int p){if(erHold||S.er[p]&ER_ON||erDone(p)>=3||(S.erToday>>p&1))return 0;const Errand*e=&errand[p][erDone(p)];return e->type!=E_CAST||hasSp(e->a);}
static int erReady(int p){const Errand*e=erCur(p);return e&&(e->type==E_GIVE?*itp(e->a)>=e->b:!!(S.er[p]&ER_MID));}
/* nói chuyện với người i. Trả 1 nếu câu chuyện là về việc nhờ */
static int errandTell(int i){   /* người được hỏi hộ */
  for(int p=0;p<NPP;p++){const Errand*e=erCur(p);if(e&&e->type==E_TELL&&e->a==i&&!(S.er[p]&ER_MID)){S.er[p]|=ER_MID;sfx(SFX_PICK);dialog(npcName[i],e->mid,A_NONE);return 1;}}
  return 0;}
static int errandTalk(int i){int p=pid[i];const char*nm=npcName[i];
  if(erReady(p)){const Errand*e=erCur(p);if(e->type==E_GIVE)*itp(e->a)-=e->b;
    S.er[p]=(S.er[p]&ER_N)+1;S.erToday|=1<<p;S.money=S.money+15>9999?9999:S.money+15;pts(5);sfx(SFX_WIN);
    sbeg();sadd(e->done);sadd("|Xong việc giúp ");sadd(nm);sadd(". Được 15đ, nhà thêm 5 điểm.");dialog(nm,sb,A_NONE);addHeart(p,HP);save();return 1;}
  if(S.told[p]<NTALE&&hearts(p)>S.told[p])return 0;   /* còn truyện chưa kể thì kể truyện trước */
  if(erOffer(p)){S.er[p]|=ER_ON;sfx(SFX_TALK);dialog(nm,errand[p][erDone(p)].ask,A_NONE);botDirty=1;return 1;}
  return 0;}
/* ------------------------------------------------------------ bấm A và dùng phép ở chỗ đánh dấu */
static const Node*erMark(int cx,int cy,int*pp){const Node*m=markAt(cx,cy,100,100+NPP*3);if(!m)return 0;int p=(m->k-100)/3,e=(m->k-100)%3;
  if(!(S.er[p]&ER_ON)||erDone(p)!=e||(S.er[p]&ER_MID))return 0;*pp=p;return m;}
static int markAct(int cx,int cy){int p;const Node*m;
  if(S.quest!=Q_DONE)return 0;
  if((m=erMark(cx,cy,&p))){const Errand*e=erCur(p);
    if(e->type==E_SPOT){S.er[p]|=ER_MID;sfx(SFX_PICK);dialog("Tìm thấy rồi!",e->mid,A_NONE);botDirty=1;}
    else{sbeg();sadd("Đúng chỗ ");sadd(npcName[pnpc[p]]);sadd(" nhờ rồi. Dùng phép ");sadd(spName[e->a]);sadd(" ở đây.");say_(sb);}
    return 1;}
  if((m=markAt(cx,cy,0,NSEC))&&!secGot(m->k)){const Secret*s=&secret[m->k];
    sbeg();sadd(s->see);sadd(hasSp(s->sp)?"|Có dấu phép lấp lánh ở đây. Thử một phép xem sao!":"|Có dấu phép lấp lánh ở đây. Hình như cần một phép con chưa học.");dialog(s->name,sb,A_NONE);return 1;}
  return 0;}
static int markCast1(int cx,int cy){int p;const Node*m;
  if((m=erMark(cx,cy,&p))){const Errand*e=erCur(p);if(e->type!=E_CAST)return 0;
    if(cur!=e->a){sbeg();sadd("Chưa đúng phép. Việc này cần phép ");sadd(spName[e->a]);sadd(".");say_(sb);return 1;}
    S.er[p]|=ER_MID;sfx(SFX_PICK);dialog("Xong rồi!",e->mid,A_NONE);return 1;}
  if((m=markAt(cx,cy,0,NSEC))&&!secGot(m->k)){const Secret*s=&secret[m->k];
    if(cur!=s->sp){say_("Chưa đúng phép. Dấu phép vẫn lấp lánh.");return 1;}
    S.sec[m->k>>4]|=1<<(m->k&15);reward(s->rk,s->rn);pts(3);sfx(SFX_WIN);
    sbeg();sadd(s->open);sadd("|");sayReward(s->rk,s->rn);sadd(" Bí mật núi Tản: ");snum(nsec());sadd("/");snum(NSEC);sadd(".");dialog(s->name,sb,A_NONE);save();return 1;}
  return 0;}
static int markCast(int x0,int y0,int cx,int cy,int cx2,int cy2){
  if(S.quest!=Q_DONE)return 0;
  if(markCast1(x0,y0)||markCast1(cx,cy))return 1;   /* dấu ngay dưới chân, rồi ô trước mặt */
  return !solidAt(cx*16+8,cy*16+8)&&markCast1(cx2,cy2);}   /* phép bay xa được hai ô nếu ô trước mặt trống */
/* ------------------------------------------------------------ sáu phép mới: bên vườn và ở chỗ trống */
static Warp homeW;
static void newGarden(void){
  switch(cur){
  case 6:if(tmin<17*60)say_("Trời còn sáng, đom đóm chưa ra. Chiều tối hãy gọi bên vườn.");
    else if(S.dayf&DF_DOM)say_("Đom đóm đã soi vườn hôm nay rồi.");
    else{int n=0;for(int i=0;i<NP;i++)if(S.p[i].st&&!ripe(&S.p[i])){S.p[i].age++;n++;}
      if(n){S.dayf|=DF_DOM;say_("Đom đóm đậu kín luống. Cây lớn thêm trong đêm!");}else say_("Đom đóm lượn quanh vườn. Chưa có cây nào đang lớn.");}
    break;
  case 7:if(S.dayf&DF_HAC)say_("Hạc bay ngang, gật đầu chào. Mai nó mới mang hạt tới.");
    else{int r=rnd()%6,k=r<3?I_HATSAO:r<5?I_HATDEN:I_HATSAM;S.dayf|=DF_HAC;give(k,1);sfx(SFX_PICK);sbeg();sadd("Hạc thả xuống vườn một ");sadd(item[k].name);sadd("!");say_(sb);}
    break;
  case 8:{int dry=0,rp=0;for(int i=0;i<NP;i++)if(S.p[i].st){if(ripe(&S.p[i]))rp++;else if(!S.p[i].wet)dry++;}
    sbeg();sadd("Đất nói: ");if(!nplanted())sadd("luống còn trống, gieo hạt đi thôi.");else{snum(dry);sadd(" cây đang khát, ");snum(rp);sadd(" cây đã chín.");}say_(sb);}
    break;
  case 9:if(S.dayf&DF_ONG)say_("Ong vẫn đang bay rợp vườn.");else{S.dayf|=DF_ONG;say_("Ong bay rợp vườn. Hôm nay hái cây nào cũng được thêm một!");}
    break;
  case 10:if(S.dayf&DF_SAM)say_("Sấm đã gọi vườn hôm nay rồi.");
    else{int n=0;for(int i=0;i<NP;i++)if(S.p[i].st&&!S.p[i].age){S.p[i].age++;n++;}
      if(n){S.dayf|=DF_SAM;say_("Sấm rền! Hạt mới gieo bật mầm: hễ nghe tiếng sấm phất cờ mà lên.");}else say_("Sấm rền trên vườn. Không có hạt nào mới gieo.");}
    break;}}
static void newFree(void){
  switch(cur){
  case 6:say_("Đom đóm bay lên, lập lòe quanh bạn.");break;
  case 7:if(indoor()||cvi>=0||zone==Z_HANG)say_("Hạc không bay vào trong này được.");
    else if(zone==Z_NHA)say_("Hạc lượn một vòng trên xóm nhà sàn.");
    else{for(int i=0;i<zones[Z_PHONG].nwarp;i++)if(zones[Z_PHONG].warp[i].to==Z_NHA)homeW=zones[Z_PHONG].warp[i];
      say_("Hạc trắng sà xuống, chở bạn về xóm nhà sàn.");autoN=0;mode=TRANS;transT=0;transW=&homeW;}
    break;
  case 8:{int n=secLeft();secShow=S.played+1;sbeg();if(n){sadd("Đất thì thầm: quanh đây còn ");snum(n);sadd(" dấu phép chưa mở.");}else sadd("Đất yên lặng. Quanh đây không còn dấu phép nào.");say_(sb);}break;
  case 9:say_("Đàn ong bay một vòng rồi về tổ.");break;
  case 10:say_("Sấm rền xa xa trên đỉnh núi.");break;}}
static void lullaby(void){
  if(S.dayf&DF_RU){say_("Hôm nay hát ru rồi. Mai hát tiếp nhé.");return;}
  S.dayf|=DF_RU;S.energy=S.energy+20>EMAX?EMAX:S.energy+20;say_("“À ơi...” Hát một câu, ngồi nghỉ một lát. Thấy khỏe hẳn ra!");}
/* lời cô Vân ở sáu bài Bùa chú mới (bài 2..7 dạy phép 6..11) */
static const char*const buaIntro[6]={
 "Hôm nay cô dạy phép Thắp đom đóm. Nét bùa lượn lên lượn xuống như đom đóm bay.|Xưa có cậu bé nhà nghèo, bắt đom đóm bỏ vào vỏ trứng làm đèn học bài. Sau cậu đỗ Trạng nguyên đấy.",
 "Hôm nay học phép Gọi hạc. Nét bùa uốn như cổ con hạc.|Hạc là bạn của trường mình. Con gọi phải nhẹ nhàng, lễ phép thì hạc mới tới.",
 "Hôm nay học phép Nghe đất. Con vốn nghe được tiếng đất như bà, phép này giúp con nghe rõ hơn.|Nét bùa đi từng lớp, như các tầng đất chồng lên nhau.",
 "Hôm nay học phép Gọi ong. Nét bùa sáu cạnh như lỗ tổ ong.|Ong chăm chỉ lắm. Một thìa mật là công ong bay tới hàng nghìn bông hoa.",
 "Hôm nay học phép Gọi sấm. Nét bùa gãy khúc như tia chớp.|“Lúa chiêm lấp ló đầu bờ, hễ nghe tiếng sấm phất cờ mà lên.” Sấm đầu mùa gọi cây cối thức dậy.",
 "Hôm nay học phép Hát ru. Nét bùa cong như cái võng.|“À ơi, con cò bay lả bay la...” Lời ru của bà, của mẹ là phép đầu tiên ai cũng được nghe."};
static const char*const buaDone[6]={
 "Đẹp lắm! Con đã học được phép Thắp đom đóm.|Đom đóm soi rõ những dòng chữ cổ đã mờ. Chiều tối gọi đom đóm bên vườn, cây lớn thêm một chút.",
 "Giỏi! Con đã học được phép Gọi hạc.|Ở ngoài trời, hạc chở con về xóm nhà sàn, lại lấy giúp đồ trên cao. Gọi bên vườn, mỗi ngày hạc thả cho một hạt giống.",
 "Tốt lắm! Con đã học được phép Nghe đất.|Đất sẽ mách chỗ có đồ chôn, và cho con biết quanh đây còn mấy dấu phép. Bên vườn, đất kể cây nào đang khát.",
 "Khéo lắm! Con đã học được phép Gọi ong.|Gọi ong bên vườn, hôm ấy hái cây nào cũng được thêm một. Ong còn dẫn đường tới chỗ có mật, có hoa.",
 "Vang lắm! Con đã học được phép Gọi sấm.|Gọi sấm bên vườn, hạt vừa gieo sẽ bật mầm. Sấm còn làm nứt những tảng đá rỗng. Đừng dùng để dọa bạn nhé!",
 "Êm lắm! Con đã học được phép Hát ru.|Con vật nào bồn chồn nghe ru cũng dịu lại. Còn con, mỗi ngày hát một lần, nghỉ một chút sẽ thấy khỏe hơn."};
/* lấp lánh ở chỗ đánh dấu: bí mật chưa mở, và chỗ của việc đang nhận */
static void markDraw(void){if(S.quest!=Q_DONE)return;for(int i=0;i<NMARK;i++){const Node*m=&marks[i];if(m->z==zone&&m->k<NSEC)push(SP_DAUPHEP,m->x*16+8,m->y*16+13,0,m->y*16+1);}}   /* phiến đá nằm sát đất: người đi đè lên trên */
static void markSparks(void){
  if(S.quest!=Q_DONE)return;
  for(int i=0;i<NMARK;i++){const Node*m=&marks[i];if(m->z!=zone)continue;int X=m->x*16+8-camx,Y=m->y*16+6-camy,p;
    if(m->k<NSEC){if(!secGot(m->k)){spark(X,Y,i);spark(X+4,Y+5,i+2);}}
    else if(erMark(m->x,m->y,&p)){spark(X-4,Y,i);spark(X+4,Y+3,i+1);spark(X,Y-6,i+3);}}}
