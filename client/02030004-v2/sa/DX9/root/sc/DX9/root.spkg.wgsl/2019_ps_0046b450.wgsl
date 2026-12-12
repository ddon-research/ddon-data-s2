struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    let _e13 = r0_;
    let _e14 = (_e11 * _e13);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    r0_.z = _e14.z;
    let _e23 = r0_;
    oC0_.w = _e23.wwww.w;
    let _e29 = r0_;
    let _e33 = c[2];
    let _e34 = (_e29.yyyy * _e33);
    r1_.x = _e34.x;
    r1_.y = _e34.y;
    r1_.z = _e34.z;
    let _e43 = r0_;
    let _e47 = c[1];
    let _e49 = r1_;
    let _e51 = ((_e43.xxxx * _e47) + _e49);
    r1_.x = _e51.x;
    r1_.y = _e51.y;
    r1_.z = _e51.z;
    let _e60 = r0_;
    let _e64 = c[3];
    let _e66 = r1_;
    let _e68 = ((_e60.zzzz * _e64) + _e66);
    r1_.x = _e68.x;
    r1_.y = _e68.y;
    r1_.z = _e68.z;
    let _e77 = r1_;
    let _e80 = c[4];
    let _e81 = (_e77 + _e80);
    r1_.x = _e81.x;
    r1_.y = _e81.y;
    r1_.z = _e81.z;
    let _e90 = r1_;
    let _e91 = _e90.xxxx;
    let _e96 = textureSample(t1_, s1_, _e91.xy);
    r2_ = _e96;
    let _e99 = r2_;
    let _e102 = r2_;
    r2_.x = (_e99.xxxx * _e102.xxxx).x;
    let _e109 = r1_;
    let _e110 = _e109.yyyy;
    let _e115 = textureSample(t1_, s1_, _e110.xy);
    r3_ = _e115;
    let _e118 = r1_;
    let _e119 = _e118.zzzz;
    let _e124 = textureSample(t1_, s1_, _e119.xy);
    r1_ = _e124;
    let _e127 = r1_;
    let _e130 = r1_;
    r2_.z = (_e127.zzzz * _e130.zzzz).z;
    let _e137 = r3_;
    let _e140 = r3_;
    r2_.y = (_e137.yyyy * _e140.yyyy).y;
    let _e148 = c[5];
    let _e151 = r2_;
    let _e153 = r0_;
    let _e154 = mix(_e153, _e151, _e148.wwww);
    r1_.x = _e154.x;
    r1_.y = _e154.y;
    r1_.z = _e154.z;
    let _e163 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e163.xxxx.w))).x;
    let _e173 = r0_;
    oC0_.x = vec4((1f / _e173.xxxx.w)).x;
    let _e183 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e183.yyyy.w))).x;
    let _e193 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e193.zzzz.w))).y;
    let _e203 = r0_;
    oC0_.z = vec4((1f / _e203.yyyy.w)).z;
    let _e213 = r0_;
    oC0_.y = vec4((1f / _e213.xxxx.w)).y;
    let _e223 = oC0_;
    return Output(_e223);
}
