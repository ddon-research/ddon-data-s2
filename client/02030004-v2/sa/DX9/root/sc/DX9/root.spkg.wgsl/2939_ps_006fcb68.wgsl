struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @location(1) out_8_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> v6_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;
var<private> oC1_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @location(5) in_v4_: vec4<f32>, @location(6) in_v5_: vec4<f32>, @location(7) in_v6_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    v6_ = in_v6_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e30 = v6_;
    let _e35 = textureSample(t1_, s1_, _e30.xy);
    r0_ = _e35;
    let _e38 = v6_;
    let _e43 = textureSample(t2_, s2_, _e38.xy);
    r1_ = _e43;
    let _e46 = r1_;
    let _e50 = c[9];
    r1_ = (_e46.yyyy + -(_e50.wwww));
    let _e56 = r1_;
    if ((((_e56.x < 0f) || (_e56.y < 0f)) || (_e56.z < 0f)) || (_e56.w < 0f)) {
        discard;
    }
    let _e70 = r0_;
    let _e73 = v1_;
    r0_.x = (_e70.wwww * _e73.wwww).x;
    let _e80 = r0_;
    let _e84 = c[7];
    r0_.y = (_e80.xxxx * _e84.wwww).y;
    let _e92 = c[12];
    let _e95 = v3_;
    let _e96 = (_e92.yyyy * _e95);
    r1_.x = _e96.x;
    r1_.y = _e96.y;
    r1_.z = _e96.z;
    let _e106 = c[11];
    r2_.x = _e106.x;
    r2_.y = _e106.y;
    r2_.z = _e106.z;
    let _e115 = r2_;
    let _e118 = c[12];
    let _e121 = r1_;
    let _e123 = ((_e115 * _e118.xxxx) + _e121);
    r1_.x = _e123.x;
    r1_.y = _e123.y;
    r1_.z = _e123.z;
    let _e132 = r1_;
    let _e135 = c[11];
    let _e137 = (_e132 + -(_e135));
    r1_.x = _e137.x;
    r1_.y = _e137.y;
    r1_.z = _e137.z;
    let _e146 = r1_;
    let _e149 = c[10];
    r1_ = vec4(dot(_e146.xyz, _e149.xyz));
    let _e156 = r1_;
    if ((((_e156.x < 0f) || (_e156.y < 0f)) || (_e156.z < 0f)) || (_e156.w < 0f)) {
        discard;
    }
    let _e171 = c[7];
    r0_.w = _e171.wwww.w;
    let _e177 = r0_;
    let _e180 = r0_;
    let _e185 = c[4];
    r0_.x = ((_e177.xxxx * -(_e180.wwww)) + _e185.xxxx).x;
    let _e193 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e193.xxxx >= vec4(0f)));
    let _e213 = r1_;
    if ((((_e213.x < 0f) || (_e213.y < 0f)) || (_e213.z < 0f)) || (_e213.w < 0f)) {
        discard;
    }
    let _e233 = vPos;
    let _e235 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e233.xyyw);
    r0_.x = _e235.x;
    r0_.z = _e235.z;
    let _e242 = r0_;
    let _e245 = c[13];
    let _e247 = (_e242 * _e245.xyyw);
    r0_.x = _e247.x;
    r0_.z = _e247.z;
    let _e254 = r0_;
    let _e255 = _e254.xzzw;
    let _e260 = textureSample(t3_, s3_, _e255.xy);
    r1_ = _e260;
    let _e263 = r0_;
    let _e267 = c[5];
    let _e270 = r1_;
    r0_.x = ((_e263.yyyy * _e267.xxxx) + -(_e270.xxxx)).x;
    let _e279 = r0_;
    let _e283 = c[13];
    r0_.x = (_e279.xxxx + -(_e283.zzzz)).x;
    let _e291 = r0_;
    r0_ = (_e291.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e302 = r0_;
    if ((((_e302.x < 0f) || (_e302.y < 0f)) || (_e302.z < 0f)) || (_e302.w < 0f)) {
        discard;
    }
    let _e316 = vFace;
    let _e318 = v2_;
    let _e321 = v2_;
    let _e325 = select(_e321, -(_e318), (_e316 >= vec4(0f)));
    r0_.x = _e325.x;
    r0_.y = _e325.y;
    r0_.z = _e325.z;
    let _e334 = v6_;
    let _e339 = textureSample(t0_, s0_, _e334.xy);
    r1_ = _e339;
    let _e342 = r1_;
    let _e350 = (_e342.wyzw + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).xxxx);
    r1_.x = _e350.x;
    r1_.y = _e350.y;
    let _e357 = r1_;
    let _e359 = r1_;
    let _e360 = (_e357 + _e359);
    r1_.x = _e360.x;
    r1_.y = _e360.y;
    let _e367 = r1_;
    let _e370 = r1_;
    r0_.w = ((_e367.xxxx * -(_e370.xxxx)) + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww).w;
    let _e385 = r1_;
    let _e388 = r1_;
    let _e392 = r0_;
    r0_.w = ((_e385.yyyy * -(_e388.yyyy)) + _e392.wwww).w;
    let _e400 = r0_;
    r1_.z = (-(_e400.wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).yyyy).z;
    let _e414 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e414.wwww.w))).w;
    let _e424 = r0_;
    r0_.w = vec4((1f / _e424.wwww.w)).w;
    let _e434 = r1_;
    let _e443 = r0_;
    r0_.w = select(_e443.wwww, vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).zzzz, (_e434.zzzz >= vec4(0f))).w;
    let _e453 = r1_;
    let _e456 = v5_;
    let _e458 = (_e453.yyyy * _e456.xxyz);
    r1_.y = _e458.y;
    r1_.z = _e458.z;
    r1_.w = _e458.w;
    let _e467 = v4_;
    let _e469 = r1_;
    let _e472 = r1_;
    let _e475 = ((_e467 * _e469.xxxx) + _e472.yzww);
    r1_.x = _e475.x;
    r1_.y = _e475.y;
    r1_.z = _e475.z;
    let _e484 = r0_;
    let _e486 = r0_;
    let _e489 = r1_;
    let _e491 = ((_e484 * _e486.wwww) + _e489);
    r0_.x = _e491.x;
    r0_.y = _e491.y;
    r0_.z = _e491.z;
    let _e500 = r0_;
    let _e507 = _e500.xyz;
    let _e511 = (_e500 * vec4(inverseSqrt(dot(_e507, _e507))));
    r1_.x = _e511.x;
    r1_.y = _e511.y;
    r1_.z = _e511.z;
    let _e520 = r1_;
    let _e524 = c[2];
    let _e525 = (_e520.yyyy * _e524);
    r0_.x = _e525.x;
    r0_.y = _e525.y;
    r0_.z = _e525.z;
    let _e534 = r1_;
    let _e538 = c[1];
    let _e540 = r0_;
    let _e542 = ((_e534.xxxx * _e538) + _e540);
    r0_.x = _e542.x;
    r0_.y = _e542.y;
    r0_.z = _e542.z;
    let _e551 = r1_;
    let _e555 = c[3];
    let _e557 = r0_;
    let _e559 = ((_e551.zzzz * _e555) + _e557);
    r0_.x = _e559.x;
    r0_.y = _e559.y;
    r0_.z = _e559.z;
    let _e568 = r0_;
    r0_.z = ((_e568.zzzz * vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww).z;
    let _e588 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e588.zzzz.w))).z;
    let _e598 = r0_;
    let _e600 = r0_;
    let _e609 = ((_e598 * _e600.zzzz) + vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz);
    r0_.x = _e609.x;
    r0_.y = _e609.y;
    let _e617 = c[8];
    r0_.z = vec4(log2(abs(_e617.wwww.w))).z;
    let _e627 = r0_;
    oC0_.z = saturate((_e627.zzzz * vec4<f32>(0.0866434f, 1f, 255f, 0f).xxxx)).z;
    let _e647 = v0_;
    r0_.z = (vec4<f32>(-1f, -0f, 0.5f, 1f).wwww + _e647.yyyy).z;
    let _e654 = r0_;
    r0_.z = vec4(log2(abs(_e654.zzzz.w))).z;
    let _e664 = r0_;
    let _e668 = c[6];
    r0_.z = (_e664.zzzz * _e668.yyyy).z;
    let _e675 = r0_;
    let _e683 = (_e675.zzzz * vec4<f32>(0.0866434f, 1f, 255f, 0f).xyyz);
    r0_.z = _e683.z;
    r0_.w = _e683.w;
    let _e690 = r0_;
    let _e691 = fract(_e690);
    r0_.z = _e691.z;
    r0_.w = _e691.w;
    let _e698 = r0_;
    let _e707 = r0_;
    let _e710 = ((_e698.wwww * -(vec4<f32>(0.003921569f, 0f, 0f, 0f))) + _e707.zwzw);
    oC1_.x = _e710.x;
    oC1_.y = _e710.y;
    let _e718 = c[14];
    oC0_.w = _e718.xxxx.w;
    let _e724 = r0_;
    oC0_.x = _e724.x;
    oC0_.y = _e724.y;
    let _e731 = r0_;
    let _e732 = _e731.xyxy;
    oC1_.z = _e732.z;
    oC1_.w = _e732.w;
    let _e739 = oC0_;
    let _e741 = oC1_;
    return Output(_e739, _e741);
}
