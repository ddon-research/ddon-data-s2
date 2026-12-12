struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e28 = vFace;
    let _e30 = v1_;
    let _e33 = v1_;
    let _e37 = select(_e33, -(_e30), (_e28 >= vec4(0f)));
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = v5_;
    let _e51 = textureSample(t0_, s0_, _e46.xy);
    r1_ = _e51;
    let _e54 = r1_;
    let _e62 = (_e54.wyzw + vec4<f32>(-0.49803922f, 1f, 0.0001f, 0.01f).xxxx);
    r1_.x = _e62.x;
    r1_.y = _e62.y;
    let _e69 = r1_;
    let _e71 = r1_;
    let _e72 = (_e69 + _e71);
    r1_.x = _e72.x;
    r1_.y = _e72.y;
    let _e79 = r1_;
    let _e82 = r1_;
    r0_.w = ((_e79.xxxx * -(_e82.xxxx)) + vec4<f32>(-0.49803922f, 1f, 0.0001f, 0.01f).yyyy).w;
    let _e97 = r1_;
    let _e100 = r1_;
    let _e104 = r0_;
    r0_.w = ((_e97.yyyy * -(_e100.yyyy)) + _e104.wwww).w;
    let _e112 = r0_;
    r1_.z = (-(_e112.wwww) + vec4<f32>(-0.49803922f, 1f, 0.0001f, 0.01f).zzzz).z;
    let _e126 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e126.wwww.w))).w;
    let _e136 = r0_;
    r0_.w = vec4((1f / _e136.wwww.w)).w;
    let _e146 = r1_;
    let _e155 = r0_;
    r0_.w = select(_e155.wwww, vec4<f32>(-0.49803922f, 1f, 0.0001f, 0.01f).wwww, (_e146.zzzz >= vec4(0f))).w;
    let _e165 = r1_;
    let _e168 = v4_;
    let _e170 = (_e165.yyyy * _e168.xxyz);
    r1_.y = _e170.y;
    r1_.z = _e170.z;
    r1_.w = _e170.w;
    let _e179 = v3_;
    let _e181 = r1_;
    let _e184 = r1_;
    let _e187 = ((_e179 * _e181.xxxx) + _e184.yzww);
    r1_.x = _e187.x;
    r1_.y = _e187.y;
    r1_.z = _e187.z;
    let _e196 = r0_;
    let _e198 = r0_;
    let _e201 = r1_;
    let _e203 = ((_e196 * _e198.wwww) + _e201);
    r0_.x = _e203.x;
    r0_.y = _e203.y;
    r0_.z = _e203.z;
    let _e212 = r0_;
    let _e219 = _e212.xyz;
    let _e223 = (_e212 * vec4(inverseSqrt(dot(_e219, _e219))));
    r1_.x = _e223.x;
    r1_.y = _e223.y;
    r1_.z = _e223.z;
    let _e232 = r1_;
    let _e236 = c[2];
    let _e237 = (_e232.yyyy * _e236);
    r0_.x = _e237.x;
    r0_.y = _e237.y;
    r0_.z = _e237.z;
    let _e246 = r1_;
    let _e250 = c[1];
    let _e252 = r0_;
    let _e254 = ((_e246.xxxx * _e250) + _e252);
    r0_.x = _e254.x;
    r0_.y = _e254.y;
    r0_.z = _e254.z;
    let _e263 = r1_;
    let _e267 = c[3];
    let _e269 = r0_;
    let _e271 = ((_e263.zzzz * _e267) + _e269);
    r0_.x = _e271.x;
    r0_.y = _e271.y;
    r0_.z = _e271.z;
    let _e280 = r0_;
    let _e282 = r0_;
    r0_.w = vec4(dot(_e280.xyz, _e282.xyz)).w;
    let _e291 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e291.wwww.w))).w;
    let _e301 = r0_;
    let _e304 = r0_;
    let _e305 = (_e301.wwww * _e304);
    r1_.x = _e305.x;
    r1_.y = _e305.y;
    let _e312 = r1_;
    let _e326 = ((_e312 * vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).xxxx) + vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).xxxx);
    r1_.x = _e326.x;
    r1_.y = _e326.y;
    let _e333 = r1_;
    r1_.z = (-(_e333.yyyy) + vec4<f32>(-0.49803922f, 1f, 0.0001f, 0.01f).yyyy).z;
    let _e347 = r1_;
    let _e348 = _e347.xzzw;
    let _e353 = textureSample(t1_, s1_, _e348.xy);
    r1_ = _e353;
    let _e356 = v5_;
    let _e361 = textureSample(t2_, s2_, _e356.xy);
    r2_ = _e361;
    let _e364 = r2_;
    let _e368 = c[8];
    r2_ = (_e364.yyyy + -(_e368.wwww));
    let _e374 = r2_;
    if ((((_e374.x < 0f) || (_e374.y < 0f)) || (_e374.z < 0f)) || (_e374.w < 0f)) {
        discard;
    }
    let _e388 = r1_;
    let _e391 = v0_;
    r0_.w = (_e388.wwww * _e391.wwww).w;
    let _e399 = c[11];
    let _e402 = v2_;
    let _e403 = (_e399.yyyy * _e402);
    r1_.x = _e403.x;
    r1_.y = _e403.y;
    r1_.z = _e403.z;
    let _e413 = c[10];
    r2_.x = _e413.x;
    r2_.y = _e413.y;
    r2_.z = _e413.z;
    let _e422 = r2_;
    let _e425 = c[11];
    let _e428 = r1_;
    let _e430 = ((_e422 * _e425.xxxx) + _e428);
    r1_.x = _e430.x;
    r1_.y = _e430.y;
    r1_.z = _e430.z;
    let _e439 = r1_;
    let _e442 = c[10];
    let _e444 = (_e439 + -(_e442));
    r1_.x = _e444.x;
    r1_.y = _e444.y;
    r1_.z = _e444.z;
    let _e453 = r1_;
    let _e456 = c[9];
    r1_ = vec4(dot(_e453.xyz, _e456.xyz));
    let _e463 = r1_;
    if ((((_e463.x < 0f) || (_e463.y < 0f)) || (_e463.z < 0f)) || (_e463.w < 0f)) {
        discard;
    }
    r1_.y = vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).yyyy.y;
    let _e486 = r0_;
    let _e490 = c[6];
    let _e493 = r1_;
    r0_.w = saturate(((_e486.wwww * _e490.wwww) + _e493.yyyy)).w;
    let _e502 = r0_;
    let _e507 = c[4];
    r1_.x = (-(_e502.wwww) + _e507.xxxx).x;
    let _e514 = r1_;
    r1_ = select(vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).wwww, vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).zzzz, (_e514.xxxx >= vec4(0f)));
    let _e534 = r1_;
    if ((((_e534.x < 0f) || (_e534.y < 0f)) || (_e534.z < 0f)) || (_e534.w < 0f)) {
        discard;
    }
    let _e554 = vPos;
    let _e555 = (vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).xxxx + _e554);
    r1_.x = _e555.x;
    r1_.y = _e555.y;
    let _e562 = r1_;
    let _e565 = c[12];
    let _e566 = (_e562 * _e565);
    r1_.x = _e566.x;
    r1_.y = _e566.y;
    let _e573 = r1_;
    let _e578 = textureSample(t3_, s3_, _e573.xy);
    r1_ = _e578;
    let _e581 = r0_;
    let _e585 = c[5];
    let _e588 = r1_;
    r0_.w = ((_e581.wwww * _e585.xxxx) + -(_e588.xxxx)).w;
    let _e597 = r0_;
    let _e601 = c[12];
    r0_.w = (_e597.wwww + -(_e601.zzzz)).w;
    let _e609 = r0_;
    r1_ = (_e609.wwww + vec4<f32>(-0.49803922f, 1f, 0.0001f, 0.01f).yyyy);
    let _e620 = r1_;
    if ((((_e620.x < 0f) || (_e620.y < 0f)) || (_e620.z < 0f)) || (_e620.w < 0f)) {
        discard;
    }
    let _e634 = r0_;
    r0_.z = ((_e634.zzzz * vec4<f32>(8f, 0.0866434f, 0.5019608f, 0f).xxxx) + vec4<f32>(8f, 0.0866434f, 0.5019608f, 0f).xxxx).z;
    let _e654 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e654.zzzz.w))).z;
    let _e664 = r0_;
    let _e666 = r0_;
    let _e675 = ((_e664 * _e666.zzzz) + vec4<f32>(0.5f, -0.0019607844f, -1f, -0f).xxxx);
    oC0_.x = _e675.x;
    oC0_.y = _e675.y;
    let _e683 = c[7];
    r0_.x = vec4(log2(abs(_e683.wwww.w))).x;
    let _e693 = r0_;
    oC0_.z = saturate((_e693.xxxx * vec4<f32>(8f, 0.0866434f, 0.5019608f, 0f).yyyy)).z;
    r0_.z = vec4<f32>(8f, 0.0866434f, 0.5019608f, 0f).zzzz.z;
    let _e716 = r0_;
    let _e720 = c[13];
    oC0_.w = (_e716.zzzz + _e720.xxxx).w;
    let _e727 = oC0_;
    return Output(_e727);
}
