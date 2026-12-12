struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = v1_;
    let _e14 = _e13.zwzw;
    let _e19 = textureSample(t1_, s1_, _e14.xy);
    r1_ = _e19;
    let _e22 = r1_;
    let _e24 = r1_;
    let _e25 = (_e22 * _e24);
    r1_.x = _e25.x;
    r1_.y = _e25.y;
    r1_.z = _e25.z;
    let _e34 = r0_;
    let _e37 = v0_;
    r0_ = (_e34.yyyy * _e37);
    let _e41 = r0_;
    let _e43 = r1_;
    r2_ = (_e41 * _e43);
    let _e47 = r2_;
    r3_.x = vec4(dot(_e47.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e61 = r0_;
    let _e63 = r1_;
    let _e66 = r3_;
    r0_ = ((_e61 * -(_e63)) + _e66.xxxx);
    let _e73 = c[2];
    let _e75 = r0_;
    let _e77 = r2_;
    r0_ = ((_e73 * _e75) + _e77);
    let _e82 = r0_;
    let _e87 = c[1];
    r1_.x = (-(_e82.wwww) + _e87.xxxx).x;
    let _e94 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e94.xxxx >= vec4(0f)));
    let _e114 = r1_;
    if ((((_e114.x < 0f) || (_e114.y < 0f)) || (_e114.z < 0f)) || (_e114.w < 0f)) {
        discard;
    }
    let _e128 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e128.xxxx.w))).x;
    let _e138 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e138.yyyy.w))).y;
    let _e148 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e148.zzzz.w))).z;
    let _e158 = r0_;
    oC0_.x = vec4((1f / _e158.xxxx.w)).x;
    let _e168 = r0_;
    oC0_.y = vec4((1f / _e168.yyyy.w)).y;
    let _e178 = r0_;
    oC0_.z = vec4((1f / _e178.zzzz.w)).z;
    let _e188 = r0_;
    oC0_.w = _e188.wwww.w;
    let _e194 = oC0_;
    return Output(_e194);
}
