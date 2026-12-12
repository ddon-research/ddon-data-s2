struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e8 = v1_;
    let _e9 = (_e6 + _e8);
    r0_.x = _e9.x;
    r0_.y = _e9.y;
    let _e16 = v1_;
    let _e18 = r0_;
    let _e21 = c[2];
    let _e25 = select(_e21, _e18, (_e16 >= vec4(0f)));
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e33 = c[2];
    let _e36 = r0_;
    let _e37 = min(_e33.zwzw, _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    let _e44 = r1_;
    let _e49 = textureSample(t0_, s0_, _e44.xy);
    r0_ = _e49;
    let _e52 = r0_;
    let _e54 = r0_;
    let _e55 = (_e52 * _e54);
    r0_.x = _e55.x;
    r0_.y = _e55.y;
    r0_.z = _e55.z;
    let _e64 = r0_;
    let _e66 = v0_;
    r0_ = (_e64 * _e66);
    let _e70 = v1_;
    let _e71 = _e70.zwzw;
    let _e76 = textureSample(t1_, s1_, _e71.xy);
    r1_ = _e76;
    let _e79 = r0_;
    let _e82 = r1_;
    r1_.y = (_e79.wwww * _e82.xxxx).y;
    let _e89 = r0_;
    let _e92 = r1_;
    let _e97 = c[1];
    r0_.w = ((_e89.wwww * -(_e92.xxxx)) + _e97.xxxx).w;
    let _e105 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e105.wwww >= vec4(0f)));
    let _e125 = r2_;
    if ((((_e125.x < 0f) || (_e125.y < 0f)) || (_e125.z < 0f)) || (_e125.w < 0f)) {
        discard;
    }
    let _e139 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e139.xxxx.w))).x;
    let _e149 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e149.yyyy.w))).y;
    let _e159 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e159.zzzz.w))).z;
    let _e169 = r0_;
    oC0_.x = vec4((1f / _e169.xxxx.w)).x;
    let _e179 = r0_;
    oC0_.y = vec4((1f / _e179.yyyy.w)).y;
    let _e189 = r0_;
    oC0_.z = vec4((1f / _e189.zzzz.w)).z;
    let _e199 = r1_;
    oC0_.w = _e199.yyyy.w;
    let _e205 = oC0_;
    return Output(_e205);
}
