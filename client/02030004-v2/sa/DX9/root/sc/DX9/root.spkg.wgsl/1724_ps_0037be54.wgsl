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
var<private> r2_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
@group(1) @binding(8) 
var t4_: texture_2d<f32>;
@group(1) @binding(9) 
var s4_: sampler;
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
    let _e62 = (_e54.wyzw + vec4<f32>(-0.49803922f, 2f, 1f, 0f).xxxx);
    r1_.x = _e62.x;
    r1_.y = _e62.y;
    let _e70 = c[7];
    let _e73 = v5_;
    let _e75 = (_e70.yyyy * _e73.xyxy);
    r1_.z = _e75.z;
    r1_.w = _e75.w;
    let _e82 = r1_;
    let _e83 = _e82.zwzw;
    let _e88 = textureSample(t1_, s1_, _e83.xy);
    r2_ = _e88;
    let _e91 = r2_;
    let _e99 = (_e91.xywy + vec4<f32>(-0.49803922f, 2f, 1f, 0f).xxxx);
    r1_.z = _e99.z;
    r1_.w = _e99.w;
    let _e106 = r1_;
    let _e109 = c[7];
    let _e111 = (_e106 * _e109.xxxx);
    r1_.z = _e111.z;
    r1_.w = _e111.w;
    let _e118 = r1_;
    let _e120 = r1_;
    let _e121 = (_e118 + _e120);
    r1_.z = _e121.z;
    r1_.w = _e121.w;
    let _e128 = r1_;
    let _e136 = r1_;
    let _e139 = ((_e128 * vec4<f32>(-0.49803922f, 2f, 1f, 0f).yyyy) + _e136.zwzw);
    r1_.x = _e139.x;
    r1_.y = _e139.y;
    let _e146 = r1_;
    let _e149 = r1_;
    r0_.w = ((_e146.xxxx * -(_e149.xxxx)) + vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz).w;
    let _e164 = r1_;
    let _e167 = r1_;
    let _e171 = r0_;
    r0_.w = ((_e164.yyyy * -(_e167.yyyy)) + _e171.wwww).w;
    let _e179 = r0_;
    r1_.z = max(_e179.wwww, vec4<f32>(-0.49803922f, 2f, 1f, 0f).wwww).z;
    let _e192 = r1_;
    r0_.w = vec4(inverseSqrt(abs(_e192.zzzz.w))).w;
    let _e202 = r0_;
    r0_.w = vec4((1f / _e202.wwww.w)).w;
    let _e212 = r1_;
    let _e215 = v4_;
    let _e217 = (_e212.yyyy * _e215.xxyz);
    r1_.y = _e217.y;
    r1_.z = _e217.z;
    r1_.w = _e217.w;
    let _e226 = v3_;
    let _e228 = r1_;
    let _e231 = r1_;
    let _e234 = ((_e226 * _e228.xxxx) + _e231.yzww);
    r1_.x = _e234.x;
    r1_.y = _e234.y;
    r1_.z = _e234.z;
    let _e243 = r0_;
    let _e245 = r0_;
    let _e248 = r1_;
    let _e250 = ((_e243 * _e245.wwww) + _e248);
    r0_.x = _e250.x;
    r0_.y = _e250.y;
    r0_.z = _e250.z;
    let _e259 = r0_;
    let _e266 = _e259.xyz;
    let _e270 = (_e259 * vec4(inverseSqrt(dot(_e266, _e266))));
    r1_.x = _e270.x;
    r1_.y = _e270.y;
    r1_.z = _e270.z;
    let _e279 = r1_;
    let _e283 = c[2];
    let _e284 = (_e279.yyyy * _e283);
    r0_.x = _e284.x;
    r0_.y = _e284.y;
    r0_.z = _e284.z;
    let _e293 = r1_;
    let _e297 = c[1];
    let _e299 = r0_;
    let _e301 = ((_e293.xxxx * _e297) + _e299);
    r0_.x = _e301.x;
    r0_.y = _e301.y;
    r0_.z = _e301.z;
    let _e310 = r1_;
    let _e314 = c[3];
    let _e316 = r0_;
    let _e318 = ((_e310.zzzz * _e314) + _e316);
    r0_.x = _e318.x;
    r0_.y = _e318.y;
    r0_.z = _e318.z;
    let _e327 = r0_;
    let _e329 = r0_;
    r0_.w = vec4(dot(_e327.xyz, _e329.xyz)).w;
    let _e338 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e338.wwww.w))).w;
    let _e348 = r0_;
    let _e351 = r0_;
    let _e352 = (_e348.wwww * _e351);
    r1_.x = _e352.x;
    r1_.y = _e352.y;
    let _e359 = r1_;
    let _e373 = ((_e359 * vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx) + vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx);
    r1_.x = _e373.x;
    r1_.y = _e373.y;
    let _e380 = r1_;
    r1_.z = (-(_e380.yyyy) + vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz).z;
    let _e394 = r1_;
    let _e395 = _e394.xzzw;
    let _e400 = textureSample(t2_, s2_, _e395.xy);
    r1_ = _e400;
    let _e403 = v5_;
    let _e408 = textureSample(t3_, s3_, _e403.xy);
    r2_ = _e408;
    let _e411 = r2_;
    let _e415 = c[9];
    r2_ = (_e411.yyyy + -(_e415.wwww));
    let _e421 = r2_;
    if ((((_e421.x < 0f) || (_e421.y < 0f)) || (_e421.z < 0f)) || (_e421.w < 0f)) {
        discard;
    }
    let _e435 = r1_;
    let _e438 = v0_;
    r0_.w = (_e435.wwww * _e438.wwww).w;
    let _e446 = c[12];
    let _e449 = v2_;
    let _e450 = (_e446.yyyy * _e449);
    r1_.x = _e450.x;
    r1_.y = _e450.y;
    r1_.z = _e450.z;
    let _e460 = c[11];
    r2_.x = _e460.x;
    r2_.y = _e460.y;
    r2_.z = _e460.z;
    let _e469 = r2_;
    let _e472 = c[12];
    let _e475 = r1_;
    let _e477 = ((_e469 * _e472.xxxx) + _e475);
    r1_.x = _e477.x;
    r1_.y = _e477.y;
    r1_.z = _e477.z;
    let _e486 = r1_;
    let _e489 = c[11];
    let _e491 = (_e486 + -(_e489));
    r1_.x = _e491.x;
    r1_.y = _e491.y;
    r1_.z = _e491.z;
    let _e500 = r1_;
    let _e503 = c[10];
    r1_ = vec4(dot(_e500.xyz, _e503.xyz));
    let _e510 = r1_;
    if ((((_e510.x < 0f) || (_e510.y < 0f)) || (_e510.z < 0f)) || (_e510.w < 0f)) {
        discard;
    }
    r1_.y = vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).yyyy.y;
    let _e533 = r0_;
    let _e537 = c[6];
    let _e540 = r1_;
    r0_.w = saturate(((_e533.wwww * _e537.wwww) + _e540.yyyy)).w;
    let _e549 = r0_;
    let _e554 = c[4];
    r1_.x = (-(_e549.wwww) + _e554.xxxx).x;
    let _e561 = r1_;
    r1_ = select(-(vec4<f32>(-0.49803922f, 2f, 1f, 0f).wwww), -(vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz), (_e561.xxxx >= vec4(0f)));
    let _e583 = r1_;
    if ((((_e583.x < 0f) || (_e583.y < 0f)) || (_e583.z < 0f)) || (_e583.w < 0f)) {
        discard;
    }
    let _e603 = vPos;
    let _e604 = (vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx + _e603);
    r1_.x = _e604.x;
    r1_.y = _e604.y;
    let _e611 = r1_;
    let _e614 = c[13];
    let _e615 = (_e611 * _e614);
    r1_.x = _e615.x;
    r1_.y = _e615.y;
    let _e622 = r1_;
    let _e627 = textureSample(t4_, s4_, _e622.xy);
    r1_ = _e627;
    let _e630 = r0_;
    let _e634 = c[5];
    let _e637 = r1_;
    r0_.w = ((_e630.wwww * _e634.xxxx) + -(_e637.xxxx)).w;
    let _e646 = r0_;
    let _e650 = c[13];
    r0_.w = (_e646.wwww + -(_e650.zzzz)).w;
    let _e658 = r0_;
    r1_ = (_e658.wwww + vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz);
    let _e669 = r1_;
    if ((((_e669.x < 0f) || (_e669.y < 0f)) || (_e669.z < 0f)) || (_e669.w < 0f)) {
        discard;
    }
    let _e683 = r0_;
    r0_.z = ((_e683.zzzz * vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).zzzz).z;
    let _e703 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e703.zzzz.w))).z;
    let _e713 = r0_;
    let _e715 = r0_;
    let _e724 = ((_e713 * _e715.zzzz) + vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx);
    oC0_.x = _e724.x;
    oC0_.y = _e724.y;
    let _e732 = c[8];
    r0_.x = vec4(log2(abs(_e732.wwww.w))).x;
    let _e742 = r0_;
    oC0_.z = saturate((_e742.xxxx * vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).wwww)).z;
    let _e757 = c[14];
    r0_.x = _e757.xxxx.x;
    let _e763 = r0_;
    oC0_.w = (_e763.xxxx + vec4<f32>(0.5019608f, 0f, 0f, 0f).xxxx).w;
    let _e776 = oC0_;
    return Output(_e776);
}
