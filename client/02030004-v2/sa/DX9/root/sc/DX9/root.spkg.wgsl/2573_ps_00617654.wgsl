struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r3_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e9 = v0_;
    r0_ = (vec4<f32>(1f, 0f, -0.0001f, 0.07f).xxyy * _e9.xyxx);
    let _e14 = r0_;
    let _e19 = textureSampleLevel(t1_, s1_, _e14.xy, _e14.w);
    r1_ = _e19;
    let _e22 = r0_;
    let _e27 = textureSampleLevel(t0_, s0_, _e22.xy, _e22.w);
    r2_ = _e27;
    let _e30 = r0_;
    let _e35 = textureSampleLevel(t2_, s2_, _e30.xy, _e30.w);
    r0_ = _e35;
    let _e38 = r1_;
    let _e41 = r2_;
    let _e42 = (-(_e38) + _e41);
    r1_.x = _e42.x;
    r1_.y = _e42.y;
    r1_.z = _e42.z;
    let _e51 = r1_;
    let _e53 = r1_;
    r0_.w = vec4(dot(_e51.xyz, _e53.xyz)).w;
    let _e62 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e62.wwww.w))).w;
    let _e72 = r0_;
    let _e75 = r1_;
    let _e76 = (_e72.wwww * _e75);
    r3_.x = _e76.x;
    r3_.y = _e76.y;
    r3_.z = _e76.z;
    let _e85 = r0_;
    r0_.w = vec4((1f / _e85.wwww.w)).w;
    r1_.w = vec4<f32>(1f, 0f, -0.0001f, 0.07f).wwww.w;
    let _e105 = c[1];
    let _e108 = r1_;
    let _e111 = r0_;
    r0_.w = ((_e105.yyyy * _e108.wwww) + -(_e111.wwww)).w;
    let _e120 = r3_;
    let _e123 = c[1];
    let _e125 = (_e120 * _e123.yyyy);
    r3_.x = _e125.x;
    r3_.y = _e125.y;
    r3_.z = _e125.z;
    let _e134 = r3_;
    let _e141 = (_e134 * vec4<f32>(1f, 0f, -0.0001f, 0.07f).wwww);
    r3_.x = _e141.x;
    r3_.y = _e141.y;
    r3_.z = _e141.z;
    let _e150 = r0_;
    let _e153 = r1_;
    let _e155 = r3_;
    let _e159 = select(_e155, _e153, (_e150.wwww >= vec4(0f)));
    r1_.x = _e159.x;
    r1_.y = _e159.y;
    r1_.z = _e159.z;
    let _e168 = r1_;
    let _e171 = c[1];
    let _e173 = (_e168 * _e171.xxxx);
    r1_.x = _e173.x;
    r1_.y = _e173.y;
    r1_.z = _e173.z;
    let _e182 = r1_;
    let _e185 = c[2];
    let _e188 = r2_;
    let _e190 = ((_e182 * _e185.yyyy) + _e188);
    r1_.x = _e190.x;
    r1_.y = _e190.y;
    r1_.z = _e190.z;
    let _e199 = r2_;
    r0_.w = (abs(_e199.wwww) + vec4<f32>(1f, 0f, -0.0001f, 0.07f).zzzz).w;
    let _e213 = r2_;
    oC0_.w = _e213.wwww.w;
    let _e219 = r0_;
    let _e222 = r1_;
    let _e224 = r0_;
    let _e228 = select(_e224, _e222, (_e219.wwww >= vec4(0f)));
    oC0_.x = _e228.x;
    oC0_.y = _e228.y;
    oC0_.z = _e228.z;
    let _e237 = oC0_;
    return Output(_e237);
}
