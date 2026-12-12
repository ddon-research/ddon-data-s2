struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e16 = c[3];
    let _e18 = abs(_e16.yzzw);
    r0_.x = _e18.x;
    r0_.y = _e18.y;
    r1_.x = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx.x;
    let _e35 = c[3];
    let _e38 = r1_;
    if (_e35.yyyy.x == _e38.xxxx.x) {
        let _e44 = vPos;
        let _e59 = ((_e44.xxyx * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xyyx) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xzzy);
        r1_.y = _e59.y;
        r1_.z = _e59.z;
        r1_.w = _e59.w;
        let _e68 = v1_;
        r2_.x = _e68.x;
        r2_.y = _e68.y;
        r2_.z = _e68.z;
        let _e77 = v2_;
        let _e78 = _e77.xyxy;
        r0_.z = _e78.z;
        r0_.w = _e78.w;
    } else {
        let _e89 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r1_.y = _e89.y;
        r1_.z = _e89.z;
        r1_.w = _e89.w;
        let _e102 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r2_.x = _e102.x;
        r2_.y = _e102.y;
        r2_.z = _e102.z;
        let _e115 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r0_.z = _e115.z;
        r0_.w = _e115.w;
    }
    let _e122 = vPos;
    let _e137 = ((_e122.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxw) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).zzyw);
    r3_.x = _e137.x;
    r3_.y = _e137.y;
    r3_.z = _e137.z;
    let _e146 = r0_;
    let _e150 = r1_;
    let _e153 = r3_;
    let _e158 = select(_e153.xyzz, _e150.yzzw, (-(_e146.xxxx) >= vec4(0f)));
    r3_.x = _e158.x;
    r3_.y = _e158.y;
    r3_.w = _e158.w;
    let _e167 = r0_;
    let _e171 = r2_;
    let _e174 = v1_;
    let _e179 = select(_e174.xxyz, _e171.xxyz, (-(_e167.xxxx) >= vec4(0f)));
    r1_.y = _e179.y;
    r1_.z = _e179.z;
    r1_.w = _e179.w;
    let _e188 = r0_;
    let _e192 = r0_;
    let _e195 = v2_;
    let _e200 = select(_e195.xyyw, _e192.zyww, (-(_e188.xxxx) >= vec4(0f)));
    r0_.x = _e200.x;
    r0_.z = _e200.z;
    let _e207 = r0_;
    let _e208 = _e207.xzzw;
    let _e213 = textureSample(t0_, s0_, _e208.xy);
    r2_ = _e213;
    let _e216 = r2_;
    let _e220 = c[4];
    r2_ = (_e216.yyyy + -(_e220.wwww));
    let _e226 = r2_;
    if ((((_e226.x < 0f) || (_e226.y < 0f)) || (_e226.z < 0f)) || (_e226.w < 0f)) {
        discard;
    }
    let _e241 = c[3];
    let _e244 = r1_;
    if (_e241.zzzz.x == _e244.xxxx.x) {
        r3_.z = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy.z;
        let _e259 = r3_;
        r2_ = _e259;
        let _e262 = r1_;
        let _e263 = _e262.yyzw;
        r0_.x = _e263.x;
        r0_.z = _e263.z;
        r0_.w = _e263.w;
    } else {
        r2_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        let _e283 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r0_.x = _e283.x;
        r0_.z = _e283.z;
        r0_.w = _e283.w;
    }
    let _e292 = r3_;
    r3_ = ((_e292.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxy) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxyx);
    let _e310 = r0_;
    let _e314 = r2_;
    let _e316 = r3_;
    r2_ = select(_e316, _e314, (-(_e310.yyyy) >= vec4(0f)));
    let _e323 = r0_;
    let _e327 = r0_;
    let _e330 = r1_;
    let _e335 = select(_e330.yzww, _e327.xzww, (-(_e323.yyyy) >= vec4(0f)));
    r0_.x = _e335.x;
    r0_.y = _e335.y;
    r0_.z = _e335.z;
    let _e344 = r0_;
    let _e347 = c[7];
    let _e349 = (_e344 * _e347.yyyy);
    r0_.x = _e349.x;
    r0_.y = _e349.y;
    r0_.z = _e349.z;
    let _e359 = c[6];
    r1_.x = _e359.x;
    r1_.y = _e359.y;
    r1_.z = _e359.z;
    let _e368 = r1_;
    let _e371 = c[7];
    let _e374 = r0_;
    let _e376 = ((_e368 * _e371.xxxx) + _e374);
    r0_.x = _e376.x;
    r0_.y = _e376.y;
    r0_.z = _e376.z;
    let _e385 = r0_;
    let _e388 = c[6];
    let _e390 = (_e385 + -(_e388));
    r0_.x = _e390.x;
    r0_.y = _e390.y;
    r0_.z = _e390.z;
    let _e399 = r0_;
    let _e402 = c[5];
    r0_ = vec4(dot(_e399.xyz, _e402.xyz));
    let _e409 = r0_;
    if ((((_e409.x < 0f) || (_e409.y < 0f)) || (_e409.z < 0f)) || (_e409.w < 0f)) {
        discard;
    }
    let _e423 = r2_;
    let _e427 = c[2];
    r0_.x = (_e423.zzzz * _e427.xxxx).x;
    let _e434 = r2_;
    let _e438 = c[8];
    let _e440 = (_e434.xxyw * _e438.xxyw);
    r0_.y = _e440.y;
    r0_.z = _e440.z;
    let _e447 = r0_;
    let _e448 = _e447.yzzw;
    let _e453 = textureSample(t1_, s1_, _e448.xy);
    r1_ = _e453;
    let _e456 = r0_;
    let _e459 = r2_;
    let _e462 = r1_;
    r0_.x = ((_e456.xxxx * _e459.wwww) + -(_e462.xxxx)).x;
    let _e471 = r0_;
    let _e475 = c[8];
    r0_.x = (_e471.xxxx + -(_e475.zzzz)).x;
    let _e483 = r0_;
    r0_ = (_e483.xxxx + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy);
    let _e494 = r0_;
    if ((((_e494.x < 0f) || (_e494.y < 0f)) || (_e494.z < 0f)) || (_e494.w < 0f)) {
        discard;
    }
    let _e508 = v0_;
    r0_.x = vec4((1f / _e508.yyyy.w)).x;
    let _e518 = r0_;
    let _e521 = v0_;
    r0_.x = (_e518.xxxx * _e521.xxxx).x;
    let _e528 = r0_;
    let _e535 = (_e528.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e535.x;
    r0_.y = _e535.y;
    r0_.z = _e535.z;
    let _e544 = r0_;
    let _e545 = fract(_e544);
    r0_.x = _e545.x;
    r0_.y = _e545.y;
    r0_.z = _e545.z;
    let _e554 = r0_;
    let _e564 = r0_;
    let _e566 = ((_e554.yzzw * -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).wwxw)) + _e564);
    oC0_.x = _e566.x;
    oC0_.y = _e566.y;
    oC0_.z = _e566.z;
    let _e576 = c[1];
    oC0_.w = _e576.yyyy.w;
    let _e582 = oC0_;
    return Output(_e582);
}
