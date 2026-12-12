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
    float shaft = 0.5 + 0.5*cos((p.y+460)*0.0177);
    float column = length(float2(frac(p.x/800+0.5)*800-400, p.y+703));
    float occlusion = lerp(0.36, 1.0, smoothstep(28, 125, column + abs(p.z)*1.3));
    gain = (0.53 + 0.37*bay + 0.28*shaft) * occlusion * tube;
    gain *= 0.38 + 0.62*smoothstep(-85, 50, p.z);
    gain += 0.24*pow(shaft, 12.0)*saturate(1-abs(p.z)*0.25);
    tint = float3(0.84, 1.0, 0.98);
    haze = 0.00039;
}
if (Spots.x > 1.5 && Spots.x < 3.5)
{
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
if (Spots.x > 6.5) gain = 5.6*tube;
float3 lit = paint * gain * tint;
float air = exp2(-haze * max(RangeCm-90, 0));
return lerp(mist, lit, air*air);
