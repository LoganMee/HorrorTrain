from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import numpy as np

target = Path(__file__).resolve().parents[1] / 'Saved' / 'ServiceArt'
target.mkdir(parents=True, exist_ok=True)
rng = np.random.default_rng(42)
atlas = Image.new('RGB', (2048, 4096), 'white')
paper, ink, jade, amber, red = '#f4f3df', '#101b24', '#027e82', '#ffae31', '#d22e21'
fonts = Path('C:/Windows/Fonts')


def word(x, y, phrase, size, color=ink, face='YuGothB.ttc', align='mm'):
    draw.text((x, y), phrase, font=ImageFont.truetype(str(fonts / face), size), fill=color, anchor=align)


def number(x, y, phrase, size, color=ink):
    word(x, y, phrase, size, color, 'bahnschrift.ttf')


def rect(left, top, right, bottom, color):
    draw.rectangle((left, top, right, bottom), fill=color)


def arrow(x, y, scale, color):
    draw.polygon([(x+scale*dx, y+scale*dy) for dx, dy in [(-25,-4),(4,-4),(-5,-14),(5,-14),(20,0),(5,14),(-5,14),(4,4),(-25,4)]],color)


for tile in range(64):
    panel = Image.new('RGB', (512, 256), 'white')
    draw = ImageDraw.Draw(panel)
    if tile in (1, 2, 17, 30):
        cols, rows = {1:(8,9), 2:(5,3), 17:(2,1), 30:(6,3)}[tile]
        for row in range(rows):
            for col in range(cols):
                left, top = 512*col//cols, 256*row//rows
                right, bottom = 512*(col+1)//cols, 256*(row+1)//rows
                gray = int(rng.integers(225,256))
                rect(left,top,right,bottom,'#959899')
                rect(left+2,top+2,right-1,bottom-1,(gray,gray,gray))
                draw.line((left+2,top+2,right-2,top+2),'white',2)
        if tile==17:
            for bolt in (12,499):
                for height in (12,243): draw.ellipse((bolt-3,height-3,bolt+3,height+3),'#979797')
    elif tile==3:
        for col in range(32):
            for row in range(5):
                left, top = 16*col, 51*row
                draw.ellipse((left,top+2,left+14,top+44),'#908879')
                draw.ellipse((left,top,left+12,top+36),'#e9e9e9')
    elif tile in (4,7):
        rect(0,0,512,256,paper)
        rect(0,142,512,188,jade)
        word(256,45,'水　無　瀬',58)
        word(256,107,'み な せ    MINASE',27)
        number(75,219,'T O K Y O' if tile==4 else 'K A W A I',20)
        number(416,219,'K A W A I' if tile==4 else 'T O K Y O',20)
        arrow(46 if tile==4 else 465,165,-1.25 if tile==4 else 1.25,paper)
        draw.ellipse((225,134,287,196),ink,paper,4)
        number(256,166,'08',31,paper)
    elif tile==5:
        rect(0,0,512,256,ink)
        rect(0,0,103,256,jade)
        number(51,128,'2',141,paper)
        word(250,74,'東京 方面',53,paper)
        number(246,166,'for TOKYO',47,paper)
        arrow(443,128,-2,paper)
        rect(115,223,495,232,jade)
    elif tile==6:
        rect(0,0,512,256,paper)
        word(28,36,'東海道線    /    LINE MAP',24,ink,align='lm')
        for row in range(2):
            top=97+row*94
            rect(20,top,489,top+6,[jade,'#2e4b8a'][row])
            for stop in range(9):
                xpos=44+stop*52
                draw.ellipse((xpos-10,top-7,xpos+10,top+13),paper,ink,4)
                word(xpos,top+29,['水無瀬','京都','熱海','新橋','品川','東京','神田','渋谷','大井'][stop],13)
                number(xpos,top-22,str(2+stop+row*9),13)
        draw.ellipse((239,87,265,113),red)
    elif tile in (8,28):
        rect(0,0,512,256,'#061013')
        if tile==8:
            word(130,45,'発車時刻',33,paper)
            number(375,46,'DEPARTURES',28,paper)
            word(256,119,'23:58    最終    東 京',46,amber)
            word(256,202,' 00:00   -- --    -- -- ',41,'#61e8a1')
        else:
            word(254,76,'まもなく 終点です',47,amber)
            number(254,180,'NEXT   /   TERMINUS',44,'#96f4b0')
        for xpos in range(0,512,5): draw.line((xpos,0,xpos,256),ink)
        for top in range(0,256,5): draw.line((0,top,512,top),ink)
    elif tile in (9,27):
        rect(0,0,512,256,['#8dc7c2','#bc5747'][tile==27])
        draw.ellipse((127,38,375,167),'#f2c47a')
        for row,color in enumerate(['#608887','#2b4b59','#172733']):
            draw.polygon([(0,115+row*22),(140,66+row*43),(261,109+row*18),(375,80+row*40),(512,139+row*23),(512,256),(0,256)],color)
        word(250,46,'旅 に 出 よ う' if tile==9 else '帰 ら な い で',40,paper)
        number(255,204,'M I N A S E   /   98',23,paper)
        rect(0,233,512,256,paper)
    elif tile==10:
        rect(0,0,512,256,paper)
        rect(0,0,512,60,red)
        word(256,30,'注 意   /   CAUTION',30,paper)
        draw.polygon([(253,70),(185,171),(320,171)],ink)
        number(253,134,'!',64,amber)
        word(256,207,'かけこみ乗車は危険です',25)
    elif tile==11:
        rect(0,0,512,256,ink)
        rect(0,0,512,15,jade)
        number(256,109,'02',175,paper)
        word(256,218,'水 無 瀬',38,paper)
    elif tile==12:
        rect(0,0,512,256,'#e7efed')
        for offset in range(3): draw.polygon([(12,135+offset*15),(260,85+offset*15),(178,125+offset*15)],'#0960a5')
        number(364,126,'K-08',77,'#084581')
        number(253,210,'M I N A S E    E X P R E S S',22)
    elif tile==13:
        rect(0,0,512,256,jade)
        arrow(255,93,4,paper)
        word(255,206,'進行方向   FORWARD',32,paper)
    elif tile==14:
        rect(0,0,512,256,'#172235')
        rect(10,6,502,21,'#83939e')
        for xpos in (8,431): rect(xpos,20,xpos+43,227,'#475766')
        for xpos in (70,270):
            draw.rounded_rectangle((xpos,85,xpos+166,267),20,'#233450')
            rect(xpos+25,86,xpos+144,118,'#919dad')
        draw.polygon([(32,0),(110,0),(327,256),(251,256)],'#556978')
    elif tile in (15,16):
        rect(0,0,512,256,'#c6c7ca')
        for top in range(0,256,12):
            for xpos in range(-10,512,21):
                draw.line((xpos,top,xpos+7,top+7,xpos+14,top),'#f7f7ed',3)
                if tile==15: rect(xpos+5,top+2,xpos+8,top+5,'#6c899d')
    elif tile==18:
        rect(0,0,512,256,ink)
        word(255,133,'A   B   指定席   C   D',47,paper)
    elif tile in (19,24):
        rect(0,0,512,256,'#09090d')
        for xpos in ([256] if tile==19 else [134,378]):
            radius=166 if tile==19 else 28
            draw.ellipse((xpos-radius,119-radius*.46,xpos+radius,119+radius*.46),'#ded5ba')
            draw.ellipse((xpos-radius*.39,119-radius*.4,xpos+radius*.39,119+radius*.4),'#5b3021')
            draw.ellipse((xpos-radius*.27,119-radius*.27,xpos+radius*.27,119+radius*.27),ink)
            draw.ellipse((xpos+5,99,xpos+19,110),paper)
    elif tile==20:
        rect(0,0,512,256,'#100b0e')
        for streak in range(86):
            xpos=int(rng.integers(512))
            draw.line((xpos,0,xpos+int(rng.integers(-6,6)),int(rng.integers(10,250))),'#8d241c',int(rng.integers(1,10)))
    elif tile in (21,22):
        rect(0,0,512,256,jade if tile==21 else red)
        word(255,70,'非常口' if tile==21 else '非常停止',59,paper)
        number(255,178,'EXIT    >' if tile==21 else 'EMERGENCY BRAKE',45,paper)
    elif tile==23:
        rect(0,0,512,256,ink)
        for xpos in (125,385):
            draw.ellipse((xpos-105,22,xpos+105,232),'#202323',paper,3)
            for angle in np.linspace(-3.8,.6,23):
                draw.line((xpos+85*np.cos(angle),127+85*np.sin(angle),xpos+97*np.cos(angle),127+97*np.sin(angle)),paper,3)
            draw.line((xpos,127,xpos+64,65),red,7)
            number(xpos,176,'KM/H',20,paper)
    elif tile==25:
        rect(0,0,512,256,paper)
        rect(0,0,512,48,'#124462')
        word(22,24,'東和商事   |   TOWA TRADING CO.',23,paper,align='lm')
        rect(23,66,165,227,'#9eb3bc')
        draw.ellipse((61,95,126,174),'#cd9773')
        draw.polygon([(60,141),(53,103),(83,83),(128,98),(130,138),(110,111),(70,125)],ink)
        draw.polygon([(25,227),(43,184),(88,171),(143,184),(163,227)],ink)
        draw.polygon([(73,174),(111,174),(94,216)],paper)
        rect(91,180,96,203,red)
        for xpos in (80,109): rect(xpos-4,136,xpos+4,138,ink)
        word(193,85,'営業部     /     SALES',20,jade,align='lm')
        word(193,132,'佐藤  直樹',41,ink,align='lm')
        word(193,171,'NAOKI  SATO',22,ink,align='lm')
        for xpos in range(194,459,4): rect(xpos,203,xpos+int(rng.integers(1,4)),231,ink)
    elif tile==26:
        rect(0,0,512,256,jade)
        arrow(100,128,-3,paper)
        word(339,82,'運転室',73,paper)
        number(339,179,'DRIVER’S CAB',42,paper)
    elif tile==29:
        for top in range(6,256,19): rect(9,top,503,top+8,'#343437')
    elif tile==31:
        rect(0,0,512,256,'#efcb62')
        for xpos in range(-50,520,62): draw.polygon([(xpos,0),(xpos+36,0),(xpos+82,256),(xpos+46,256)],'#252b2c')
    elif tile==41:
        # Panoramic LED display: art is stretched to fit the frame over the door.
        rect(0,0,512,256,'#06171e')
        rect(0,0,512,53,'#025861')
        word(52,27,'\u6700\u7d42\u96fb\u8eca',20,paper)
        number(256,27,'MINASE     >     TOKYO',24,paper)
        number(464,27,'23:58',23,paper)
        rect(42,121,459,134,'#78a7aa')
        for i,(jp,en) in enumerate(zip(['\u6c34\u7121\u702c','\u5ddd\u4e95','\u5c0f\u5ddd','\u9752\u8449','\u85e4\u91ce','\u54c1\u5ddd','\u6771\u4eac'],['MINASE','KAWAI','OGAWA','AOBA','FUJINO','SHINAGAWA','TOKYO'])):
            x=41+i*68
            draw.ellipse((x-9,111,x+9,145),ink,paper,4)
            word(x,82,jp,23,amber if i==4 else paper)
            number(x,173,en,12 if i==5 else 16,amber if i==4 else paper)
        rect(0,203,512,256,'#112732')
        number(256,229,'LOCAL    /    STOPS AT ALL STATIONS',21,paper)
    elif tile==42:
        rect(0,0,512,256,ink)
        rect(20,10,492,48,'#194347')
        number(256,27,'AUTH    _   _   _   _',24,paper)
        for i,key in enumerate('123456789<0#'):
            x,y=102+i%3*154,77+i//3*50
            rect(x-67,y-21,x+67,y+21,'#425561')
            number(x,y,key,35,paper)
    elif tile==43:
        rect(0,0,512,256,ink)
        number(256,62,'PLATFORM     /     02',49,paper)
        arrow(250,165,6,amber)
    elif 44<=tile<=53:
        rect(0,0,512,256,ink)
        rect(0,0,512,15,jade)
        number(256,109,f'0{tile-44}',175,paper)
        word(256,218,'\u6c34 \u7121 \u702c',38,paper)
    elif tile==54:
        rect(0,0,512,256,'#0d1117')
        word(256,76,'\u6c34 \u7121 \u702c',80,amber)
        number(256,187,'MINASE',77,amber)
    elif tile==55:
        rect(0,0,512,256,ink)
        number(256,73,'K - 09',63,paper)
        number(256,181,'LAST   SERVICE',48,amber)
    elif tile==56:
        rect(0,0,512,256,'#111b20')
        for x,tag,angle in [(130,'BC   /   kPa',2.9),(382,'MR   /   kPa',.28)]:
            for r,c in [(122,'#40525b'),(118,'#05090b'),(109,'#d6dacc'),(105,'#121d20')]:
                draw.ellipse((x-r,128-r,x+r,128+r),c)
            for i,theta in enumerate(np.linspace(2.35,7.08,41)):
                c=red if i>=34 else paper
                dx,dy=np.cos(theta),np.sin(theta)
                r=78 if i%5==0 else 89
                draw.line((x+98*dx,128+98*dy,x+r*dx,128+r*dy),c,3)
                if i%5==0: number(x+67*dx,128+67*dy,str(i*20),13,paper)
            number(x,171,tag,15,paper)
            draw.line((x,128,x+88*np.cos(angle),128+88*np.sin(angle)),amber,5)
            draw.ellipse((x-7,121,x+7,135),paper)
    elif tile==57:
        rect(0,0,512,256,'#061823')
        rect(0,0,512,43,'#295663')
        word(80,21,'\u904b\u8ee2\u60c5\u5831',28,paper)
        number(380,20,'ATC     /     K-08',24,paper)
        number(146,121,'428',119,'#ffac4b')
        number(303,149,'km/h',32,paper)
        rect(360,63,487,166,'#27353c')
        number(424,85,'LIMIT',20,paper)
        number(424,132,'285',47,'#e48961')
        for i in range(39): rect(20+12*i,191,28+12*i,213,'#62bba4' if i<25 else '#df4136')
        number(251,235,'0                   150                 300                450',18,paper)
    elif tile==58:
        rect(0,0,512,256,'#931912')
        draw.rounded_rectangle((6,7,505,248),13,outline='#ff9777',width=6)
        word(254,74,'\u901f \u5ea6 \u8d85 \u904e',63,'#fffad4')
        number(256,178,'SPEED ALERT',66,'#fffad4')
    elif tile==59:
        rect(0,0,512,256,'#192934')
        for i,label in enumerate(('ATC','EB','PWR','ATS','DOOR','AIR','LINE','RADIO','VCB','BATT','TEST','AUX')):
            x,y=65+(i%4)*127,45+(i//4)*84
            c=('#598a79' if i in (0,2,4,6,9) else '#b0782c' if i in (1,3) else '#384751')
            rect(x-56,y-32,x+56,y+32,c)
            number(x,y,label,28,paper)
    elif tile==60:
        rect(0,0,512,256,'#eee8d4')
        word(256,25,'\u904b \u8ee2 \u6642 \u523b \u8868',27,ink)
        for i,name in enumerate(('MINASE','KAWAI','OGAWA','AOBA','FUJINO','SHINAGAWA','TOKYO')):
            y=64+28*i
            rect(12,y-14,500,y-13,'#6b818d')
            number(122,y,name,19,ink)
            number(325,y,'23:58' if not i else f'00:{i*6:02}',19,ink)
            number(449,y,f'{i+1:02}',19,ink)
        for x in (12,237,396,499): rect(x,50,x+1,244,ink)
    elif tile==61:
        rect(0,0,512,256,'#222f35')
        for i,label in enumerate(('POWER','COAST','BRAKE')):
            number(88+i*167,128,label,36,paper)
            rect(26+i*167,47,150+i*167,59,'#a3c1bf')
    elif tile==62:
        rect(0,0,512,256,'#ae231b')
        word(256,66,'\u975e \u5e38 \u505c \u6b62',69,paper)
        number(256,177,'EMERGENCY BRAKE',51,paper)
    elif tile==63:
        rect(0,0,512,256,'#283641')
        number(256,70,'K-08    /    01',59,paper)
        word(256,170,'\u904b\u8ee2\u53f0',66,paper)
    elif tile>=32:
        rect(0,0,512,256,ink)
        number(130,122,f'{41-tile:02}',148,paper)
        rect(265,25,269,230,jade)
        word(380,80,'号車',54,paper)
        number(380,170,'CAR',43,paper)
    pixels=np.array(panel,dtype=float)
    pixels+=rng.normal(0,10 if tile in (1,2,15,16,30) else 4,(256,512,1))
    atlas.paste(Image.fromarray(np.uint8(np.clip(pixels,0,255))),(tile%4*512,tile//4*256))

atlas.save(target/'T_Line.png')
