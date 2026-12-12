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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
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
        let _e46 = vPos;
        let _e61 = ((_e46.xxyx * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xyyx) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xzzy);
        r1_.y = _e61.y;
        r1_.z = _e61.z;
        r1_.w = _e61.w;
        let _e70 = v2_;
        r2_.x = _e70.x;
        r2_.y = _e70.y;
        r2_.z = _e70.z;
        let _e79 = v3_;
        r3_.x = _e79.x;
        r3_.y = _e79.y;
        let _e86 = v1_;
        r3_.z = _e86.wwww.z;
    } else {
        let _e96 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r1_.y = _e96.y;
        r1_.z = _e96.z;
        r1_.w = _e96.w;
        let _e109 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r2_.x = _e109.x;
        r2_.y = _e109.y;
        r2_.z = _e109.z;
        let _e122 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r3_.x = _e122.x;
        r3_.y = _e122.y;
        r3_.z = _e122.z;
    }
    let _e131 = vPos;
    let _e146 = ((_e131.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxw) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).zzyw);
    r4_.x = _e146.x;
    r4_.y = _e146.y;
    r4_.z = _e146.z;
    let _e155 = r0_;
    let _e159 = r1_;
    let _e162 = r4_;
    let _e167 = select(_e162.xyzz, _e159.yzzw, (-(_e155.xxxx) >= vec4(0f)));
    r4_.x = _e167.x;
    r4_.y = _e167.y;
    r4_.w = _e167.w;
    let _e176 = r0_;
    let _e180 = r2_;
    let _e183 = v2_;
    let _e188 = select(_e183.xxyz, _e180.xxyz, (-(_e176.xxxx) >= vec4(0f)));
    r1_.y = _e188.y;
    r1_.z = _e188.z;
    r1_.w = _e188.w;
    let _e197 = v3_;
    r2_.x = _e197.x;
    r2_.y = _e197.y;
    let _e204 = v1_;
    r2_.z = _e204.wwww.z;
    let _e210 = r0_;
    let _e214 = r3_;
    let _e217 = r2_;
    let _e222 = select(_e217.xyyz, _e214.xyyz, (-(_e210.xxxx) >= vec4(0f)));
    r0_.x = _e222.x;
    r0_.z = _e222.z;
    r0_.w = _e222.w;
    let _e231 = r0_;
    let _e232 = _e231.xzzw;
    let _e237 = textureSample(t0_, s0_, _e232.xy);
    r2_ = _e237;
    let _e240 = r0_;
    let _e241 = _e240.xzzw;
    let _e246 = textureSample(t1_, s1_, _e241.xy);
    r3_ = _e246;
    let _e249 = r3_;
    let _e253 = c[5];
    r3_ = (_e249.yyyy + -(_e253.wwww));
    let _e259 = r3_;
    if ((((_e259.x < 0f) || (_e259.y < 0f)) || (_e259.z < 0f)) || (_e259.w < 0f)) {
        discard;
    }
    let _e273 = r0_;
    let _e276 = r2_;
    r0_.x = (_e273.wwww * _e276.wwww).x;
    let _e283 = r0_;
    let _e287 = c[3];
    r4_.z = (_e283.xxxx * _e287.wwww).z;
    let _e295 = c[4];
    let _e298 = r1_;
    if (_e295.zzzz.x == _e298.xxxx.x) {
        let _e304 = r4_;
        r2_ = _e304;
        let _e307 = r1_;
        let _e308 = _e307.yyzw;
        r0_.x = _e308.x;
        r0_.z = _e308.z;
        r0_.w = _e308.w;
    } else {
        r2_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        let _e328 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r0_.x = _e328.x;
        r0_.z = _e328.z;
        r0_.w = _e328.w;
    }
    let _e337 = r0_;
    let _e341 = r2_;
    let _e343 = r4_;
    r2_ = select(_e343, _e341, (-(_e337.yyyy) >= vec4(0f)));
    let _e350 = r0_;
    let _e354 = r0_;
    let _e357 = r1_;
    let _e362 = select(_e357.yzww, _e354.xzww, (-(_e350.yyyy) >= vec4(0f)));
    r0_.x = _e362.x;
    r0_.y = _e362.y;
    r0_.z = _e362.z;
    let _e371 = r0_;
    let _e374 = c[8];
    let _e376 = (_e371 * _e374.yyyy);
    r0_.x = _e376.x;
    r0_.y = _e376.y;
    r0_.z = _e376.z;
    let _e386 = c[7];
    r1_.x = _e386.x;
    r1_.y = _e386.y;
    r1_.z = _e386.z;
    let _e395 = r1_;
    let _e398 = c[8];
    let _e401 = r0_;
    let _e403 = ((_e395 * _e398.xxxx) + _e401);
    r0_.x = _e403.x;
    r0_.y = _e403.y;
    r0_.z = _e403.z;
    let _e412 = r0_;
    let _e415 = c[7];
    let _e417 = (_e412 + -(_e415));
    r0_.x = _e417.x;
    r0_.y = _e417.y;
    r0_.z = _e417.z;
    let _e426 = r0_;
    let _e429 = c[6];
    r0_ = vec4(dot(_e426.xyz, _e429.xyz));
    let _e436 = r0_;
    if ((((_e436.x < 0f) || (_e436.y < 0f)) || (_e436.z < 0f)) || (_e436.w < 0f)) {
        discard;
    }
    let _e450 = r2_;
    let _e455 = c[1];
    r0_.x = (-(_e450.zzzz) + _e455.xxxx).x;
    let _e462 = r0_;
    r0_ = select(-(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx), -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy), (_e462.xxxx >= vec4(0f)));
    let _e484 = r0_;
    if ((((_e484.x < 0f) || (_e484.y < 0f)) || (_e484.z < 0f)) || (_e484.w < 0f)) {
        discard;
    }
    let _e498 = r2_;
    let _e502 = c[2];
    r0_.x = (_e498.zzzz * _e502.xxxx).x;
    let _e509 = r2_;
    let _e513 = c[9];
    let _e515 = (_e509.xxyw * _e513.xxyw);
    r0_.y = _e515.y;
    r0_.z = _e515.z;
    let _e522 = r0_;
    let _e523 = _e522.yzzw;
    let _e528 = textureSample(t2_, s2_, _e523.xy);
    r1_ = _e528;
    let _e531 = r0_;
    let _e534 = r2_;
    let _e537 = r1_;
    r0_.x = ((_e531.xxxx * _e534.wwww) + -(_e537.xxxx)).x;
    let _e546 = r0_;
    let _e550 = c[9];
    r0_.x = (_e546.xxxx + -(_e550.zzzz)).x;
    let _e558 = r0_;
    r0_ = (_e558.xxxx + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy);
    let _e569 = r0_;
    if ((((_e569.x < 0f) || (_e569.y < 0f)) || (_e569.z < 0f)) || (_e569.w < 0f)) {
        discard;
    }
    let _e583 = v0_;
    r0_.x = vec4((1f / _e583.yyyy.w)).x;
    let _e593 = r0_;
    let _e596 = v0_;
    r0_.x = (_e593.xxxx * _e596.xxxx).x;
    let _e603 = r0_;
    let _e610 = (_e603.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e610.x;
    r0_.y = _e610.y;
    r0_.z = _e610.z;
    let _e619 = r0_;
    let _e620 = fract(_e619);
    r0_.x = _e620.x;
    r0_.y = _e620.y;
    r0_.z = _e620.z;
    let _e629 = r0_;
    let _e639 = r0_;
    let _e641 = ((_e629.yzzw * -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).wwxw)) + _e639);
    oC0_.x = _e641.x;
    oC0_.y = _e641.y;
    oC0_.z = _e641.z;
    let _e651 = c[1];
    oC0_.w = _e651.yyyy.w;
    let _e657 = oC0_;
    return Output(_e657);
}
