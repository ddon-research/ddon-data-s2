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
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    let _e28 = (_e25 * _e27);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    r0_.z = _e28.z;
    let _e37 = v0_;
    let _e40 = r0_;
    let _e44 = c[3];
    r0_.w = ((_e37.wwww * _e40.wwww) + -(_e44.xxxx)).w;
    let _e54 = c[3];
    let _e59 = c[3];
    r1_.x = (-(_e54.xxxx) + _e59.yyyy).x;
    let _e66 = r1_;
    r1_.x = vec4((1f / _e66.xxxx.w)).x;
    let _e76 = r0_;
    let _e79 = r1_;
    r0_.w = saturate((_e76.wwww * _e79.xxxx)).w;
    let _e87 = r0_;
    let _e92 = c[2];
    r1_.x = (-(_e87.wwww) + _e92.xxxx).x;
    let _e99 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e99.xxxx >= vec4(0f)));
    let _e119 = r1_;
    if ((((_e119.x < 0f) || (_e119.y < 0f)) || (_e119.z < 0f)) || (_e119.w < 0f)) {
        discard;
    }
    let _e133 = r0_;
    let _e136 = r0_;
    let _e137 = (_e133.wwww * _e136);
    r0_.x = _e137.x;
    r0_.y = _e137.y;
    r0_.z = _e137.z;
    let _e146 = r0_;
    let _e149 = c[1];
    let _e151 = (_e146 * _e149.xxxx);
    r0_.x = _e151.x;
    r0_.y = _e151.y;
    r0_.z = _e151.z;
    let _e160 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e160.xxxx.w))).x;
    let _e170 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e170.yyyy.w))).y;
    let _e180 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e180.zzzz.w))).z;
    let _e190 = r0_;
    oC0_.x = vec4((1f / _e190.xxxx.w)).x;
    let _e200 = r0_;
    oC0_.y = vec4((1f / _e200.yyyy.w)).y;
    let _e210 = r0_;
    oC0_.z = vec4((1f / _e210.zzzz.w)).z;
    let _e220 = r0_;
    oC0_.w = _e220.wwww.w;
    let _e226 = oC0_;
    return Output(_e226);
}
