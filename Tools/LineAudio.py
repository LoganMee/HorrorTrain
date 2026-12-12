from pathlib import Path
import numpy as np
from scipy.io.wavfile import write
from scipy.signal import butter, sosfilt

dest = Path(__file__).resolve().parents[1] / 'Saved/ServiceArt'
dest.mkdir(exist_ok=True, parents=True)
rate = 44100
rng = np.random.default_rng(8)


def clock(seconds):
    return np.arange(int(rate * seconds)) / rate


def tone(t, hz):
    return np.sin(2 * np.pi * hz * t)


def wind(t, low, high, source=rng):
    filt = butter(3, [low, high], btype='bandpass', fs=rate, output='sos')
    x = sosfilt(filt, source.normal(size=len(t)))
    return x / x.std()


def save(name, x, level=.83, loop=False):
    if loop:
        n = rate
        mix = np.linspace(0, 1, n)
        x[:n] = x[:n]*mix + x[-n:]*(1-mix)
        x = x[:-n]
    else:
        x[:180] *= np.linspace(0, 1, 180)
        x[-2205:] *= np.linspace(1, 0, 2205)
        for seconds, gain in ((.061, .24), (.097, .17), (.19, .11), (.315, .075)):
            offset = int(rate * seconds)
            x[offset:] += gain*x[:-offset]
    write(dest / ('S_' + name + '.wav'), rate, (level * 32767 * x / abs(x).max()).astype('<i2'))


t = clock(9)
save('Room', wind(t, 44, 210) + .21*wind(t, 500, 3500) + .7*tone(t, 100) +
     .19*tone(t, 200) + .12*tone(t, 801)*(.6+.4*tone(t, 3)), .43, True)
beat = np.exp(-22*(t % .5)) + .71*np.exp(-29*((t+.112) % .5))
save('Rail', .9*wind(t, 30, 155) + .33*wind(t, 195, 750) + .13*wind(t, 750, 5300) +
     beat*(1.45*wind(t, 110, 600)+.33*wind(t, 1800, 2900)) + .48*tone(t, 66), .98, True)
save('Drone', tone(t, 41.25)+.72*tone(t, 42)+.67*tone(t, 82.5)+.24*tone(t, 174.75) +
     wind(t, 301, 305)*(.28+.23*tone(t, .125))+.24*wind(t, 55, 93), .69, True)

t = clock(1.65)
save('Step', wind(t, 96, 315)*np.exp(-36*t)+.24*wind(t, 420, 2300)*np.exp(-19*t)+
     .4*wind(t, 60, 170)*np.exp(-42*abs(t-.087)))
save('Slam', (wind(t, 100, 540)+.26*wind(t, 450, 5200))*np.exp(-21*abs(t-.16)) +
     (tone(t, 67)+.32*tone(t, 153))*np.exp(-7*abs(t-.17)) + .31*wind(t, 500, 1500)*np.exp(-16*t))
save('Hiss', wind(t, 920, 6400)*np.exp(-5*t) + .39*wind(t, 87, 235)*np.exp(-7*abs(t-.33)), .54)
save('Knock', (tone(t, 113)+.24*tone(t, 321)+.64*wind(t, 135, 860)) *
     sum(np.exp(-35*abs(t-start)) for start in (.02,.23,.62)))
save('Signal', tone(t, 740)*np.exp(-4*t), .31)
t = clock(4)
save('Whisper', (wind(t, 600, 790)+.83*wind(t, 1740, 2110)+.42*wind(t, 3400, 7100))*
     sum(np.exp(-width*(t-start)**2) for width,start in ((46,.45),(11,1.15),(28,1.69),(5,2.55))), .57)
chime = np.zeros_like(t)
for i, hz in enumerate((659.26, 880, 987.77, 1318.51, 830.61, 659.26)):
    u = np.maximum(0, t - i*.292)
    chime += (tone(u,hz)+.21*tone(u,hz*2.006)+.07*tone(u,hz*3.01))*np.exp(-2.8*u)*(1-np.exp(-100*u))
save('Bell', chime, .47)

# A worn two-tone platform gong, heard again at half speed in the false station.
gong = np.zeros_like(t)
for start, hz in ((0, 523.25), (.64, 392)):
    u = np.maximum(0, t-start)
    for ratio, gain, fall in ((1,1,1.9), (1.006,.47,2), (2.67,.45,4.2), (4.16,.26,6.1)):
        gong += gain*tone(u,hz*ratio)*np.exp(-fall*u)*(1-np.exp(-300*u))
save('NorthBell', np.tanh(gong), .48)
t = clock(5.4)
save('Brake', (wind(t, 33, 360)+.4*wind(t, 1350, 4900)+tone(t, 884-40*t)+
     .62*tone(t, 911-42*t))*np.sin(t*np.pi/5.4)**1.4 + 1.6*wind(t, 41, 155)*np.exp(-7*abs(t-4.74)))

t = clock(2.35)
# Wheel flange scrape. Fixed steel resonances chatter under pressure, then
# release on the same frame as the car stops. Only the tail rings out.
stop = 1.55
bite = np.minimum(1, t/.035) * np.clip((stop-t)/.028, 0, 1)
pressure = .5 + .5*np.minimum(t/1.23, 1)
chatter = np.clip(.76+.24*wind(t, 12, 48)+.12*tone(t, 18), .15, 1.3)
grit = wind(t, 520, 5700)
metal = np.random.default_rng(83)
steel = wind(t, 1190, 1240, metal) + .72*wind(t, 2090, 2150, metal) + .39*wind(t, 3650, 3830, metal)
friction = np.tanh((.68*grit+.62*steel)*pressure*chatter) + .31*wind(t, 145, 680)
clamp = np.exp(-28*abs(t-stop))*(1.65*wind(t, 60, 465, metal)+.43*grit)
ring = np.maximum(t-stop, 0)
tail = (.6*tone(ring, 176)+.31*tone(ring, 512)+.19*tone(ring, 1557))*np.exp(-9*ring)
save('Skid', bite*friction + np.tanh(clamp) + tail, .94)
t = clock(.85)
save('Latch', sum(np.exp(-42*abs(t-a)) for a in (.035,.19,.256))*
     (wind(t, 215, 920)+.51*wind(t, 2050, 6250)) + .39*tone(t, 1430)*np.exp(-12*t))
t = clock(9)
save('Gale', wind(t, 44, 387)+.3*wind(t, 530, 2370)+.21*wind(t, 740, 762) +
     wind(t, 55, 185)*(.68+.5*tone(t,.625)), .94, True)

# Hand-turned fastener, chair frames tearing free, and the final approach.
t = clock(1.1)
save('Turn', (wind(t, 930, 2200) + tone(t, 620+140*t)) *
     sum(np.exp(-125*(t-at)**2) for at in (.14,.39,.64)) +
     1.4*wind(t, 2200, 6200)*np.exp(-52*abs(t-.82)), .59)
t = clock(2.2)
save('Tear', (.42*wind(t, 55, 194) + .21*wind(t, 1200, 5500) + tone(t, 116+99*t)) *
     np.exp(-6*abs(t-.29)) + 2.3*wind(t, 60, 710)*np.exp(-17*abs(t-.46)) +
     wind(t, 150, 2900)*np.exp(-24*abs(t-1.12)), .94)
t = clock(3.8)
save('Horn', sum(tone(t, hz+3.5*t) for hz in (221,277,330,443,556,666)) *
     np.minimum(1,t*.55)**2 + wind(t, 75, 480)*.17*t**2, .98)
t = clock(4.1)
save('Impact', (wind(t, 43, 290)*1.8 + wind(t, 1050, 7300)*.8)*np.exp(-4*t) +
     1.1*wind(t, 150, 950)*np.exp(-7*abs(t-.22)) + tone(t, 54-4*t)*np.exp(-1.8*t) +
     .14*tone(t, 2690)*np.exp(-1.1*t), 1)
