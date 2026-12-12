struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e9 = v0_;
    r0_ = (vec4<f32>(1f, 0f, 10f, 20f).xxyy * _e9.xyxx);
    let _e14 = r0_;
    let _e19 = textureSampleLevel(t0_, s0_, _e14.xy, _e14.w);
    r1_ = _e19;
    let _e22 = r0_;
    let _e27 = textureSampleLevel(t1_, s1_, _e22.xy, _e22.w);
    r2_ = _e27;
    let _e30 = r1_;
    if (_e30.xxxx.x >= vec4<f32>(1f, 0f, 10f, 20f).yyyy.x) {
        let _e42 = r0_;
        let _e47 = textureSampleLevel(t2_, s2_, _e42.xy, _e42.w);
        r0_ = _e47;
        let _e51 = c[1];
        r0_.w = vec4((1f / _e51.yyyy.w)).w;
        let _e61 = r0_;
        let _e64 = r1_;
        r1_.y = (_e61.wwww * _e64.xxxx).y;
        let _e71 = r1_;
        r3_.x = fract(_e71.yyyy).x;
        let _e78 = r1_;
        let _e81 = r3_;
        r1_.y = (_e78.yyyy + -(_e81.xxxx)).y;
        let _e90 = c[1];
        let _e93 = r1_;
        let _e97 = r1_;
        r1_.x = ((_e90.yyyy * -(_e93.yyyy)) + _e97.xxxx).x;
        let _e105 = r1_;
        let _e109 = c[1];
        r1_.x = (_e105.xxxx + _e109.xxxx).x;
        let _e116 = r0_;
        let _e119 = r1_;
        r3_.x = (_e116.wwww * _e119.xxxx).x;
        let _e126 = r1_;
        let _e130 = c[1];
        r0_.w = (_e126.yyyy + _e130.xxxx).w;
        let _e138 = c[1];
        r1_.x = vec4((1f / _e138.zzzz.w)).x;
        let _e148 = r0_;
        let _e151 = r1_;
        r3_.y = (_e148.wwww * _e151.xxxx).y;
        let _e162 = vec4<f32>(1f, 0f, 10f, 20f).yyyy;
        r3_.z = _e162.z;
        r3_.w = _e162.w;
        let _e169 = r3_;
        let _e170 = _e169.xyww;
        let _e175 = textureSampleLevel(t1_, s1_, _e170.xy, _e170.w);
        r4_ = _e175;
        let _e178 = r3_;
        let _e183 = textureSampleLevel(t2_, s2_, _e178.xy, _e178.w);
        r3_ = _e183;
        let _e186 = r2_;
        let _e188 = r4_;
        let _e190 = (_e186 + -(_e188));
        r4_.x = _e190.x;
        r4_.y = _e190.y;
        r4_.z = _e190.z;
        let _e199 = r4_;
        let _e201 = r4_;
        r0_.w = vec4(dot(_e199.xyz, _e201.xyz)).w;
        let _e210 = r0_;
        let _e212 = r3_;
        let _e214 = (_e210 + -(_e212));
        r0_.x = _e214.x;
        r0_.y = _e214.y;
        r0_.z = _e214.z;
        let _e223 = r0_;
        let _e225 = r0_;
        r0_.x = vec4(dot(_e223.xyz, _e225.xyz)).x;
        let _e234 = r1_;
        let _e243 = r2_;
        r0_.y = ((_e234.zzzz * vec4<f32>(1f, 0f, 10f, 20f).zzzz) + abs(_e243.wwww)).y;
        let _e252 = r1_;
        let _e261 = r4_;
        r0_.z = ((_e252.wwww * vec4<f32>(1f, 0f, 10f, 20f).zzzz) + abs(_e261.wwww)).z;
        let _e270 = r0_;
        let _e274 = r0_;
        r1_.x = (-(_e270.xxxx) + _e274.wwww).x;
        let _e281 = r0_;
        let _e284 = r1_;
        r1_.x = (_e281.yyyy * _e284.xxxx).x;
        let _e291 = r0_;
        let _e294 = r0_;
        r1_.y = (_e291.xxxx + _e294.wwww).y;
        let _e301 = r0_;
        let _e304 = r1_;
        r0_.z = (_e301.zzzz * _e304.yyyy).z;
        let _e311 = r0_;
        let _e314 = r1_;
        let _e317 = r0_;
        r0_.y = ((_e311.yyyy * _e314.yyyy) + _e317.zzzz).y;
        let _e325 = r0_;
        r0_.y = vec4((1f / _e325.yyyy.w)).y;
        let _e335 = r0_;
        let _e338 = r1_;
        r0_.y = (_e335.yyyy * _e338.xxxx).y;
        let _e345 = r0_;
        let _e348 = r4_;
        let _e349 = (_e345.yyyy * _e348);
        r1_.x = _e349.x;
        r1_.y = _e349.y;
        r1_.z = _e349.z;
        let _e358 = r1_;
        let _e362 = c[2];
        let _e365 = r2_;
        let _e367 = ((-(_e358) * _e362.xxxx) + _e365);
        oC0_.x = _e367.x;
        oC0_.y = _e367.y;
        oC0_.z = _e367.z;
        let _e376 = r0_;
        let _e385 = r0_;
        r0_.x = ((_e376.xxxx * vec4<f32>(1f, 0f, 10f, 20f).wwww) + -(_e385.wwww)).x;
        let _e394 = r0_;
        let _e397 = r2_;
        let _e401 = r2_;
        oC0_.w = select(-(abs(_e401.wwww)), abs(_e397.wwww), (_e394.xxxx >= vec4(0f))).w;
    } else {
        let _e413 = r2_;
        oC0_ = _e413;
    }
    let _e416 = oC0_;
    return Output(_e416);
}
