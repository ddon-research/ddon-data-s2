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
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = v0_;
    r0_ = (_e13.yyyy * _e16);
    let _e21 = c[2];
    r1_ = _e21;
    let _e24 = r0_;
    let _e26 = r1_;
    let _e29 = c[3];
    r0_ = ((_e24 * _e26) + _e29);
    let _e34 = r0_;
    r1_.x = vec4(dot(_e34.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e49 = c[4];
    let _e51 = r1_;
    let _e54 = r0_;
    r2_ = mix(_e54, _e51.xxxx, _e49);
    let _e58 = v1_;
    let _e59 = _e58.zwzw;
    let _e64 = textureSample(t1_, s1_, _e59.xy);
    r0_ = _e64;
    let _e67 = r0_;
    let _e70 = r2_;
    r0_.y = (_e67.xxxx * _e70.wwww).y;
    let _e77 = r2_;
    let _e80 = r0_;
    let _e85 = c[1];
    r0_.x = ((_e77.wwww * -(_e80.xxxx)) + _e85.xxxx).x;
    let _e93 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e93.xxxx >= vec4(0f)));
    let _e113 = r1_;
    if ((((_e113.x < 0f) || (_e113.y < 0f)) || (_e113.z < 0f)) || (_e113.w < 0f)) {
        discard;
    }
    let _e127 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e127.xxxx.w))).x;
    let _e137 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e137.yyyy.w))).z;
    let _e147 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e147.zzzz.w))).w;
    let _e157 = r0_;
    oC0_.x = vec4((1f / _e157.xxxx.w)).x;
    let _e167 = r0_;
    oC0_.y = vec4((1f / _e167.zzzz.w)).y;
    let _e177 = r0_;
    oC0_.z = vec4((1f / _e177.wwww.w)).z;
    let _e187 = r0_;
    oC0_.w = _e187.yyyy.w;
    let _e193 = oC0_;
    return Output(_e193);
}
