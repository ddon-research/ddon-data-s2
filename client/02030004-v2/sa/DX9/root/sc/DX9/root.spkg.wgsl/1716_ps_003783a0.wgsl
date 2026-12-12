struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r5_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e18 = c[4];
    let _e20 = abs(_e18.yzzw);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r1_.x = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx.x;
    let _e37 = c[4];
    let _e40 = r1_;
    if (_e37.yyyy.x == _e40.xxxx.x) {
        let _e46 = v2_;
        r2_.x = _e46.x;
        r2_.y = _e46.y;
        r2_.z = _e46.z;
        let _e55 = v1_;
        r2_.w = _e55.wwww.w;
        let _e61 = v3_;
        r3_ = _e61;
        let _e64 = vPos;
        let _e79 = ((_e64.xxyx * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xyyx) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xzzy);
        r1_.y = _e79.y;
        r1_.z = _e79.z;
        r1_.w = _e79.w;
    } else {
        r2_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r3_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        let _e106 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r1_.y = _e106.y;
        r1_.z = _e106.z;
        r1_.w = _e106.w;
    }
    let _e115 = v2_;
    r4_.x = _e115.x;
    r4_.y = _e115.y;
    r4_.z = _e115.z;
    let _e124 = v1_;
    r4_.w = _e124.wwww.w;
    let _e130 = r0_;
    let _e134 = r2_;
    let _e136 = r4_;
    r2_ = select(_e136, _e134, (-(_e130.xxxx) >= vec4(0f)));
    let _e143 = r0_;
    let _e147 = r3_;
    let _e149 = v3_;
    r3_ = select(_e149, _e147, (-(_e143.xxxx) >= vec4(0f)));
    let _e156 = vPos;
    let _e171 = ((_e156.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxw) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).zzyw);
    r4_.x = _e171.x;
    r4_.y = _e171.y;
    r4_.z = _e171.z;
    let _e180 = r0_;
    let _e184 = r1_;
    let _e187 = r4_;
    let _e192 = select(_e187.xyzz, _e184.yzzw, (-(_e180.xxxx) >= vec4(0f)));
    r4_.x = _e192.x;
    r4_.y = _e192.y;
    r4_.w = _e192.w;
    let _e201 = r3_;
    let _e202 = _e201.zwzw;
    let _e207 = textureSample(t0_, s0_, _e202.xy);
    r5_ = _e207;
    let _e210 = r5_;
    let _e214 = c[5];
    let _e218 = c[5];
    let _e221 = ((_e210.yyyy * _e214.zyww) + _e218.xyyw);
    r0_.x = _e221.x;
    r0_.z = _e221.z;
    let _e228 = r0_;
    let _e230 = r3_;
    let _e232 = (_e228 + _e230.xyyw);
    r0_.x = _e232.x;
    r0_.z = _e232.z;
    let _e239 = r0_;
    let _e240 = _e239.xzzw;
    let _e245 = textureSample(t1_, s1_, _e240.xy);
    r5_ = _e245;
    let _e248 = r3_;
    let _e253 = textureSample(t2_, s2_, _e248.xy);
    r3_ = _e253;
    let _e256 = r3_;
    let _e260 = c[6];
    r3_ = (_e256.yyyy + -(_e260.wwww));
    let _e266 = r3_;
    if ((((_e266.x < 0f) || (_e266.y < 0f)) || (_e266.z < 0f)) || (_e266.w < 0f)) {
        discard;
    }
    let _e280 = r2_;
    let _e283 = r5_;
    r0_.x = (_e280.wwww * _e283.wwww).x;
    let _e290 = r0_;
    let _e294 = c[3];
    r4_.z = (_e290.xxxx * _e294.wwww).z;
    let _e302 = c[4];
    let _e305 = r1_;
    if (_e302.zzzz.x == _e305.xxxx.x) {
        let _e311 = r4_;
        r1_ = _e311;
        let _e314 = r2_;
        let _e315 = _e314.xyyz;
        r0_.x = _e315.x;
        r0_.z = _e315.z;
        r0_.w = _e315.w;
    } else {
        r1_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        let _e335 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r0_.x = _e335.x;
        r0_.z = _e335.z;
        r0_.w = _e335.w;
    }
    let _e344 = r0_;
    let _e348 = r1_;
    let _e350 = r4_;
    r1_ = select(_e350, _e348, (-(_e344.yyyy) >= vec4(0f)));
    let _e357 = r0_;
    let _e361 = r0_;
    let _e364 = r2_;
    let _e368 = select(_e364, _e361.xzww, (-(_e357.yyyy) >= vec4(0f)));
    r0_.x = _e368.x;
    r0_.y = _e368.y;
    r0_.z = _e368.z;
    let _e377 = r0_;
    let _e380 = c[9];
    let _e382 = (_e377 * _e380.yyyy);
    r0_.x = _e382.x;
    r0_.y = _e382.y;
    r0_.z = _e382.z;
    let _e392 = c[8];
    r2_.x = _e392.x;
    r2_.y = _e392.y;
    r2_.z = _e392.z;
    let _e401 = r2_;
    let _e404 = c[9];
    let _e407 = r0_;
    let _e409 = ((_e401 * _e404.xxxx) + _e407);
    r0_.x = _e409.x;
    r0_.y = _e409.y;
    r0_.z = _e409.z;
    let _e418 = r0_;
    let _e421 = c[8];
    let _e423 = (_e418 + -(_e421));
    r0_.x = _e423.x;
    r0_.y = _e423.y;
    r0_.z = _e423.z;
    let _e432 = r0_;
    let _e435 = c[7];
    r0_ = vec4(dot(_e432.xyz, _e435.xyz));
    let _e442 = r0_;
    if ((((_e442.x < 0f) || (_e442.y < 0f)) || (_e442.z < 0f)) || (_e442.w < 0f)) {
        discard;
    }
    let _e456 = r1_;
    let _e461 = c[1];
    r0_.x = (-(_e456.zzzz) + _e461.xxxx).x;
    let _e468 = r0_;
    r0_ = select(-(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx), -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy), (_e468.xxxx >= vec4(0f)));
    let _e490 = r0_;
    if ((((_e490.x < 0f) || (_e490.y < 0f)) || (_e490.z < 0f)) || (_e490.w < 0f)) {
        discard;
    }
    let _e504 = r1_;
    let _e508 = c[2];
    r0_.x = (_e504.zzzz * _e508.xxxx).x;
    let _e515 = r1_;
    let _e519 = c[10];
    let _e521 = (_e515.xxyw * _e519.xxyw);
    r0_.y = _e521.y;
    r0_.z = _e521.z;
    let _e528 = r0_;
    let _e529 = _e528.yzzw;
    let _e534 = textureSample(t3_, s3_, _e529.xy);
    r2_ = _e534;
    let _e537 = r0_;
    let _e540 = r1_;
    let _e543 = r2_;
    r0_.x = ((_e537.xxxx * _e540.wwww) + -(_e543.xxxx)).x;
    let _e552 = r0_;
    let _e556 = c[10];
    r0_.x = (_e552.xxxx + -(_e556.zzzz)).x;
    let _e564 = r0_;
    r0_ = (_e564.xxxx + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy);
    let _e575 = r0_;
    if ((((_e575.x < 0f) || (_e575.y < 0f)) || (_e575.z < 0f)) || (_e575.w < 0f)) {
        discard;
    }
    let _e589 = v0_;
    r0_.x = vec4((1f / _e589.yyyy.w)).x;
    let _e599 = r0_;
    let _e602 = v0_;
    r0_.x = (_e599.xxxx * _e602.xxxx).x;
    let _e609 = r0_;
    let _e616 = (_e609.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e616.x;
    r0_.y = _e616.y;
    r0_.z = _e616.z;
    let _e625 = r0_;
    let _e626 = fract(_e625);
    r0_.x = _e626.x;
    r0_.y = _e626.y;
    r0_.z = _e626.z;
    let _e635 = r0_;
    let _e645 = r0_;
    let _e647 = ((_e635.yzzw * -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).wwxw)) + _e645);
    oC0_.x = _e647.x;
    oC0_.y = _e647.y;
    oC0_.z = _e647.z;
    let _e657 = c[1];
    oC0_.w = _e657.yyyy.w;
    let _e663 = oC0_;
    return Output(_e663);
}
