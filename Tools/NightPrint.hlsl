float3 p = SurfacePos.xyz;
float3 paint = Paper.rgb * pow(max(Dye.rgb, 0.001), 2.15);
float3 tint = float3(0.88, 0.98, 1.05);
float tube = 0.985 + 0.015 * sin(Seconds * 97.0);
float gain = 0.84 * tube;
float haze = 0.00056;
float3 mist = float3(0.004, 0.008, 0.013);
float bay = 0.5 + 0.5*cos(p.x*0.015708);
if (Spots.x > 0.5 && Spots.x < 1.5)
{
    float shaft = 0.5 + 0.5*cos((p.y+470)*0.0177);
    float column = length(float2(frac(p.x/800+0.5)*800-400, p.y+703));
    float occlusion = lerp(.33, 1.0, smoothstep(28,125,column + abs(p.z)*1.3));
    // Dead sections in the main light trough. Their pools disappear on the floor too.
    float gap = min(abs(p.x+1200), abs(p.x-1600));
    float live = lerp(.22,1.0,smoothstep(135,320,gap));
    float bank = 1.0 - (1.0-live)*saturate(1.35-abs(p.y+470)/460);
    gain = (.38 + .19*bay + .29*shaft) * bank * occlusion * tube;
    gain *= .28 + .72*smoothstep(-50,130,p.z);
    gain += .19*pow(shaft,18.0)*bank*saturate(1-abs(p.z)*.25);
    tint = float3(.78,.97,1.0);
    mist = float3(.006,.011,.013);
    haze = .00057;
}
if (Spots.x > 1.5 && Spots.x < 3.5)
{
    tint = lerp(float3(1.09,.98,.85), tint, saturate(Spots.y*.32));
    float flash = 1.0 - Pulse * (0.67 + 0.32*sin(Seconds*42));
    float row = 0.5 + 0.5*cos(p.x*0.03927);
    float band = frac((p.x+Travel-sign(p.y)*158)/860+0.5);
    float streak = smoothstep(0.23, 0.48, min(band, 1-band)) * saturate(Travel);
    float dim = 1.0 - Spots.y*0.086;
    float contact = lerp(0.38, 1.0, saturate(p.z*0.012 + 1.0-abs(p.y)/74));
    gain = (0.45+0.32*row+0.22*bay)*dim*tube*flash*contact;
    gain += streak * 0.37 * saturate(abs(p.y)/140.0);
    if (Spots.x > 2.5) gain = 4.8*dim*tube*flash;
    haze = 0.0009;
    if (Spots.y > 4.5) mist = float3(0.017,0.001,0.002);
}
if (Spots.x > 6.5 && Spots.x < 7.5) gain = 5.6*tube;
if (abs(Spots.x - 5) < .5) gain = 5.6*tube;
float3 lit = paint * gain * tint;
float air = exp2(-haze * max(RangeCm-90, 0));
float3 result = lerp(mist, lit, air*air);
// Only the tunnel and opposing train share the bank of fog outside the cab.
if (CabFog > 0 && ((Spots.x > 3.5 && Spots.x < 5.5) || Spots.x > 7.5))
{
    float2 ray = -ToEye.yz / max(0.1, -ToEye.x);
    float d = max(0, RangeCm - 175);
    float eddy = sin(ray.x*12+Seconds*.8+sin(ray.y*9-Seconds));
    float billow = sin(ray.y*18 + 2*eddy+Seconds*1.2) + eddy;
    float3 veil = float3(.093,.13,.16) * (.95 + .068*billow - .58*length(ray));
    float through = exp2(-d * (.003 + billow*.00027));
    float3 cloud = lerp(veil, lit, through);
    // Scatter the pair of headlights through the mist long before the body breaks through.
    if (TrainRange > 0)
    {
        float2 delta = float2(abs(ray.x),ray.y) - float2(108,-7)/TrainRange;
        float radius = .005 + 35/TrainRange;
        float r = length(delta / radius);
        float power = smoothstep(0,1,1-TrainRange/20200);
        float beam = (2.5*exp2(-r*r*1.4) + .33*exp2(-r*.55)) * power;
        cloud += float3(1,.87,.59) * beam * smoothstep(280,680,RangeCm);
        if (Spots.x > 8.5) cloud += lit * (.035 + 7*power);
    }
    result = lerp(result, cloud, CabFog);
}
return result;
