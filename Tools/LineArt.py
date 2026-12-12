from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import numpy as np

target = Path(__file__).resolve().parents[1] / 'Saved' / 'ServiceArt'
target.mkdir(parents=True, exist_ok=True)
rng = np.random.default_rng(42)
atlas = Image.new('RGB', (2048, 4096), 'white')
paper, ink, jade, amber, red = '#f7e9c6', '#141c1d', '#19453c', '#ffc467', '#a53526'
brass = '#d5ad69'
fonts = Path('C:/Windows/Fonts')
stops = ['СЕВЕРНАЯ', 'ЗАВОД', 'ДЕПО', 'МОСТ', 'СОСНЫ', 'МАЯК', 'ПОРТ']
latin = ['SEVERNAYA', 'ZAVOD', 'DEPO', 'MOST', 'SOSNY', 'MAYAK', 'PORT']


def word(x, y, phrase, size, color=ink, face='arialbd.ttf', align='mm', width=480):
    font = ImageFont.truetype(str(fonts / face), size)
    length = font.getlength(phrase)
    if length > width:
        font = font.font_variant(size=int(size * width / length))
    draw.text((x, y), phrase, font=font, fill=color, anchor=align)


def number(x, y, phrase, size, color=ink):
    word(x, y, phrase, size, color, 'bahnschrift.ttf')


def rect(left, top, right, bottom, color):
    draw.rectangle((left, top, right, bottom), fill=color)


def enamel(bg=jade, border=brass):
    rect(0, 0, 512, 256, bg)
    draw.rounded_rectangle((7, 7, 504, 248), 15, outline=border, width=4)
    for x in (19, 492):
        for y in (19, 236):
            draw.ellipse((x-4,y-4,x+4,y+4),border)


def emblem(x, y, r, color=brass):
    for side in (-1, 1):
        for i in range(3):
            draw.line((x+side*r*.38, y+r*(i-1)*.28, x+side*r*(1.85-i*.32), y+r*(i-1)*.28), color, max(2,round(r*.14)))
    draw.polygon([(x+dx*r,y+dy*r) for dx,dy in [(0,-1.2),(.23,-.22),(.95,0),(.23,.22),(0,1.2),(-.23,.22),(-.95,0),(-.23,-.22)]],color)


def arrow(x, y, scale, color):
    draw.polygon([(x+scale*dx, y+scale*dy) for dx, dy in [(-25,-4),(4,-4),(-5,-14),(5,-14),(20,0),(5,14),(-5,14),(4,4),(-25,4)]],color)


def noise(cols, rows):
    field = rng.standard_normal((rows,cols)).astype('float32')
    return np.asarray(Image.fromarray(field).resize((512,256),Image.Resampling.BICUBIC))


def grain(values):
    panel.paste(Image.fromarray(np.uint8(np.clip(values,0,255))).convert('RGB'))


for tile in range(64):
    panel = Image.new('RGB', (512, 256), 'white')
    draw = ImageDraw.Draw(panel)
    if tile in (1,2,30):
        y,x = np.indices((256,512))
        if tile == 30:  # veneer cut along the grain
            knots = y*.42 + noise(5,12)*2 + noise(4,44)*.4
            grain(218 + noise(6,130)*13 + noise(3,24)*9 + np.sin(knots)*11)
        else:
            vein = x*.012 + y*.019 + noise(6,5)*.5 + noise(27,13)*.09 + noise(98,49)*.04
            grain(229 + noise(8,4)*6 + noise(50,25)*4 + 9*np.cos(vein) - 21*np.exp(-90*np.sin(vein*2)**2))
            if tile==2:
                for top in range(0,256,128):
                    for left in range(0,512,128):
                        draw.rectangle((left,top,left+127,top+127),outline='#706e69',width=2)
                        draw.line((left+2,top+2,left+125,top+2),'white',2)
    elif tile==17:
        grain(244 + noise(8,5)*5 - 16*abs(noise(90,2)))
        draw.rectangle((0,0,511,255),outline='#a7a39a',width=2)
        for bolt in (12,499):
            for height in (12,243): draw.ellipse((bolt-3,height-3,bolt+3,height+3),'#979797')
    elif tile==3:
        for col in range(32):
            for row in range(5):
                left, top = 16*col, 51*row
                draw.ellipse((left,top+2,left+14,top+44),'#908879')
                draw.ellipse((left,top,left+12,top+36),'#e9e9e9')
    elif tile in (4,7):
        rect(0,0,512,256,'#d5d7d1')
        word(256,101,'С Е В Е Р Н А Я',76,'#202326',width=464)
        word(256,193,'S E V E R N A Y A',31,'#383d3b')
    elif tile==5:
        rect(0,0,512,256,'#15191a')
        rect(125,23,128,233,'#bcbfba')
        word(62,48,'ПУТЬ',28,'#d7d8d4')
        number(62,146,'2',144,'#e6e8e4')
        word(259,93,'ПОРТ',73,'#e6e8e4')
        number(259,180,'P O R T',41,'#bcbfba')
        arrow(437,129,-2.05,'#e6e8e4')
    elif tile in (6,41):
        # The moving lamp on the panoramic route display follows these seven centres.
        rect(0,0,512,256,ink if tile==41 else paper)
        rect(0,0,512,53,jade)
        emblem(43,26,17)
        word(236,26,'СЕВЕРНАЯ    —    ПОРТ',26,paper)
        number(456,27,'23:58',25,amber)
        rect(41,122,449,134,brass if tile==41 else red)
        for i,(name,en) in enumerate(zip(stops,latin)):
            x=41+i*68
            fg = (amber if i==4 else paper) if tile==41 else ink
            draw.ellipse((x-9,112,x+9,144),ink,fg,4)
            word(x,82,name,17,fg,width=64)
            word(x,176,en,16,fg,width=64)
        rect(0,206,512,256,red if tile==6 else '#382720')
        number(256,230,'LOCAL     /     STOPS AT ALL STATIONS',21,paper)
    elif tile in (8,28):
        rect(0,0,512,256,'#0e1314')
        if tile==8:
            word(256,43,'ОТПРАВЛЕНИЕ    /    DEPARTURES',25,paper)
            word(256,119,'23:58    ПОРТ    02',49,amber)
            number(256,202,'00:00     – – – –      – –',43,'#dccca1')
        else:
            word(254,76,'КОНЕЧНАЯ',67,amber)
            number(254,180,'NEXT   /   TERMINUS',44,paper)
        for top in range(0,256,5): draw.line((0,top,512,top),ink)
    elif tile in (9,27):
        # Winter at the harbour. The return print loses its ice and lighthouse beam.
        night = tile==27
        snow = '#b6573a' if night else '#e9dfbd'
        rect(0,0,512,256,'#682422' if night else '#89aca9')
        draw.ellipse((281,5,444,170),'#ef8150' if night else '#df643b')
        for i in range(18):
            x=i*29
            h=int(rng.integers(77,122))
            rect(x,h,x+31,152,'#415557' if not night else '#31191b')
            if i%4==0: rect(x+6,h-47,x+15,h,ink)
        draw.polygon([(0,123),(189,155),(512,114),(512,239),(0,239)],snow)
        for i in range(30):
            x,y=int(rng.integers(490)),int(rng.integers(148,204))
            rect(x,y,x+int(rng.integers(85)),y+2,ink if night else '#639398')
        for x,h in ((63,174),(130,115),(452,98),(498,160)):
            for i in range(3):
                y=211-h+i*h*.19
                w=h*(.16+i*.045)
                draw.polygon([(x,y),(x-w,y+h*.49),(x+w,y+h*.49)],ink)
        draw.polygon([(274,195),(297,64),(325,64),(346,195)],ink)
        for y in (84,133): rect(300,y,322,y+19,snow)
        if not night: draw.polygon([(310,55),(0,9),(0,75)],paper)
        rect(288,40,334,69,ink)
        rect(297,46,325,61,red if night else paper)
        draw.polygon([(280,40),(310,15),(342,40)],ink)
        rect(0,201,512,256,ink)
        word(256,228,'НЕ ВОЗВРАЩАЙСЯ' if night else 'БЕЛОЕ МОРЕ',37,paper,'timesbd.ttf')
        draw.rectangle((4,4,507,251),outline=paper,width=5)
    elif tile==10:
        enamel(paper,red)
        rect(12,12,499,72,red)
        word(256,43,'ВНИМАНИЕ',42,paper)
        draw.polygon([(253,79),(193,167),(315,167)],ink)
        number(253,136,'!',57,amber)
        word(256,203,'БЕРЕГИСЬ ПОЕЗДА',38,ink)
    elif tile==11 or 44<=tile<=53:
        rect(0,0,512,256,ink)
        number(256,109,f'{2 if tile==11 else tile-44:02}',169,paper)
        word(256,214,'СЕВЕРНАЯ',32,'#cbceca')
    elif tile==12:
        enamel(jade)
        emblem(111,112,48)
        word(344,107,'ЭР–98',74,paper)
        word(253,200,'СЕВЕРНАЯ ЛИНИЯ',32,brass)
    elif tile==13:
        enamel(jade)
        arrow(255,91,4,paper)
        word(255,193,'ВПЕРЁД   /   FORWARD',33,paper)
    elif tile==14:
        rect(0,0,512,256,'#132325')
        rect(10,6,502,21,'#939888')
        for xpos in (8,431): rect(xpos,20,xpos+43,227,'#445653')
        for xpos in (70,270):
            draw.rounded_rectangle((xpos,85,xpos+166,267),20,'#442828')
            rect(xpos+25,86,xpos+144,98,'#896951')
        draw.polygon([(32,0),(110,0),(327,256),(251,256)],'#4a5852')
    elif tile in (15,16):
        grain(228 + noise(18,10)*9 + noise(125,100)*8)
        if tile==15:
            for x in range(-512,1024,64):
                for side in (-1,1):
                    draw.line((x,0,x+side*256,256),'#acaaa8',3)
                    draw.line((x+2,0,x+2+side*256,256),'#fcfcfc',1)
        else:
            for y in range(8,256,16):
                for x in range(8,512,16): draw.ellipse((x-5,y-5,x+5,y+5),outline='#807f79',width=2)
    elif tile==18:
        enamel()
        word(255,128,'МЕСТА   1 – 4',61,paper)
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
    elif tile in (21,22,62):
        enamel(jade if tile==21 else red,paper)
        word(255,77,'ВЫХОД' if tile==21 else 'СТОП-КРАН',63,paper)
        number(255,178,'EXIT    >' if tile==21 else 'EMERGENCY BRAKE',47,paper)
    elif tile==23:
        rect(0,0,512,256,ink)
        for r,c in ((253,brass),(242,ink),(229,paper)):
            draw.ellipse((256-r,128-r/2,256+r,128+r/2),c)
        for i in range(60):
            theta = np.pi*i/30
            def clock_point(r):
                return 256+2*r*np.sin(theta),128-r*np.cos(theta)
            draw.line((*clock_point(109),*clock_point(88 if i%5==0 else 101)),ink,6 if i%5==0 else 2)
        emblem(256,177,17,red)
        draw.line((256,128,252,60),ink,13)
        draw.line((256,128,214,30),ink,7)
        draw.ellipse((245,122,267,134),red)
    elif tile==25:
        enamel('#e1d1aa','#96533f')
        rect(0,0,512,50,'#792921')
        emblem(50,25,20,paper)
        word(285,26,'СЕВЕРОГРАД   /   ТЭЦ–2',28,paper)
        rect(23,66,165,231,'#948f7e')
        draw.ellipse((61,95,126,172),'#d5b99a')
        draw.polygon([(60,141),(54,104),(70,86),(110,83),(130,103),(124,133),(109,110),(70,119)],ink)
        draw.polygon([(25,229),(41,187),(89,169),(145,181),(163,229)],ink)
        draw.polygon([(70,173),(113,173),(92,207)],'#722c2a')
        for x in (79,106):
            rect(x-8,128,x+8,131,ink)
            rect(x-4,135,x+4,137,ink)
        rect(84,156,102,158,'#785141')
        word(193,78,'ПРОПУСК   № 0473',22,red,align='lm')
        word(193,119,'Алексей Морозов',32,ink,'timesbd.ttf','lm')
        number(302,154,'ALEKSEI MOROZOV',24,ink)
        word(193,188,'ЭЛЕКТРИК',20,jade,align='lm')
        number(269,217,'14    XII    1998',21)
        for r in (41,36): draw.ellipse((432-r,195-r,432+r,195+r),outline='#485684',width=2)
        word(432,191,'ТЭЦ–2',16,'#485684')
        emblem(432,211,9,'#485684')
    elif tile==26:
        enamel()
        arrow(100,128,-3,paper)
        word(339,82,'КАБИНА',63,paper)
        number(339,179,'DRIVER’S CAB',39,brass)
    elif tile==29:
        for top in range(6,256,19): rect(9,top,503,top+8,'#343437')
    elif tile==31:
        rect(0,0,512,256,'#efcb62')
        for xpos in range(-50,520,62): draw.polygon([(xpos,0),(xpos+36,0),(xpos+82,256),(xpos+46,256)],'#252b2c')
    elif 32<=tile<=40:
        enamel()
        number(130,123,f'{41-tile:02}',150,paper)
        rect(260,31,264,225,brass)
        word(380,89,'ВАГОН',48,paper)
        number(380,171,'CAR',41,brass)
    elif tile==42:
        enamel(ink)
        emblem(256,126,108)
    elif tile==43:
        enamel(ink)
        word(256,68,'ПЛАТФОРМА   02',48,paper)
        arrow(250,164,5,amber)
    elif tile in (54,55):
        enamel(ink)
        word(256,79,'СЕВЕРНАЯ' if tile==54 else 'ПОРТ',79,amber)
        number(256,183,'SEVERNAYA' if tile==54 else 'PORT',61,paper)
    elif tile==56:
        rect(0,0,512,256,'#111b20')
        for x,tag,angle in [(130,'ТЦ  /  кПа',2.9),(382,'ГР  /  кПа',.28)]:
            for r,c in [(122,'#937144'),(118,'#05090b'),(109,'#d6dacc'),(105,'#121d20')]:
                draw.ellipse((x-r,128-r,x+r,128+r),c)
            for i,theta in enumerate(np.linspace(2.35,7.08,41)):
                c=red if i>=34 else paper
                dx,dy=np.cos(theta),np.sin(theta)
                r=78 if i%5==0 else 89
                draw.line((x+98*dx,128+98*dy,x+r*dx,128+r*dy),c,3)
                if i%5==0: number(x+67*dx,128+67*dy,str(i*20),13,paper)
            word(x,171,tag,15,paper)
            draw.line((x,128,x+88*np.cos(angle),128+88*np.sin(angle)),amber,5)
            draw.ellipse((x-7,121,x+7,135),paper)
    elif tile==57:
        rect(0,0,512,256,'#161b17')
        rect(0,0,512,43,jade)
        word(128,21,'СКОРОСТЬ',28,paper)
        word(393,20,'ЭР–98   /   01',24,paper)
        number(146,121,'428',119,'#ffac4b')
        word(303,149,'км/ч',30,paper)
        rect(360,63,487,166,'#37342b')
        word(424,85,'ПРЕДЕЛ',20,paper)
        number(424,132,'120',47,'#e48961')
        for i in range(39): rect(20+12*i,191,28+12*i,213,'#82ad79' if i<11 else '#df4136')
        number(251,235,'0                   150                 300                450',18,paper)
    elif tile==58:
        enamel('#931912','#ff9777')
        word(254,74,'ПРЕВЫШЕНИЕ',54,'#fffad4')
        number(254,178,'SPEED ALERT',66,'#fffad4')
    elif tile==59:
        rect(0,0,512,256,'#202f27')
        for i,label in enumerate(('АЛС','СТОП','ТОК','БД','ДВЕРИ','ТМ','СЕТЬ','СВЯЗЬ','ВВ','АКБ','ТЕСТ','РЕЗ')):
            x,y=65+(i%4)*127,45+(i//4)*84
            c=('#55755b' if i in (0,2,4,6,9) else '#b0782c' if i in (1,3) else '#384139')
            rect(x-56,y-32,x+56,y+32,c)
            word(x,y,label,26,paper)
    elif tile==60:
        rect(0,0,512,256,'#eee8d4')
        word(256,25,'РАСПИСАНИЕ  /  № 98',27,ink)
        for i,name in enumerate(stops):
            y=64+28*i
            rect(12,y-14,500,y-13,'#6b818d')
            word(122,y,name,19,ink)
            number(325,y,'23:58' if not i else f'00:{i*6:02}',19,ink)
            number(449,y,f'{i+1:02}',19,ink)
        for x in (12,237,396,499): rect(x,50,x+1,244,ink)
    elif tile==61:
        rect(0,0,512,256,'#222f28')
        for i,label in enumerate(('ТЯГА','ВЫБЕГ','ТОРМОЗ')):
            word(88+i*167,128,label,32,paper)
            rect(26+i*167,47,150+i*167,59,brass)
    elif tile==63:
        enamel()
        word(256,70,'ЭР–98    /    01',52,brass)
        word(256,170,'КАБИНА',66,paper)
    else:
        assert tile==0
    pixels=np.array(panel,dtype=float)
    pixels+=rng.normal(0,10 if tile in (1,2,15,16,30) else 4,(256,512,1))
    atlas.paste(Image.fromarray(np.uint8(np.clip(pixels,0,255))),(tile%4*512,tile//4*256))

atlas.save(target/'T_Line.png')
