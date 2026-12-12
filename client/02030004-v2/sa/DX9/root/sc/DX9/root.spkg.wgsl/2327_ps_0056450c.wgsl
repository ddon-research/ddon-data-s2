struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    r0_ = _e4;
    let _e7 = v0_;
    let _e9 = r0_;
    let _e12 = c[3];
    r0_ = ((_e7 * _e9) + _e12);
    let _e17 = r0_;
    let _e22 = c[1];
    r1_.x = (-(_e17.wwww) + _e22.xxxx).x;
    let _e29 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e29.xxxx >= vec4(0f)));
    let _e49 = r1_;
    if ((((_e49.x < 0f) || (_e49.y < 0f)) || (_e49.z < 0f)) || (_e49.w < 0f)) {
        discard;
    }
    let _e63 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e63.xxxx.w))).x;
    let _e73 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e73.yyyy.w))).y;
    let _e83 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e83.zzzz.w))).z;
    let _e93 = r0_;
    oC0_.x = vec4((1f / _e93.xxxx.w)).x;
    let _e103 = r0_;
    oC0_.y = vec4((1f / _e103.yyyy.w)).y;
    let _e113 = r0_;
    oC0_.z = vec4((1f / _e113.zzzz.w)).z;
    let _e123 = r0_;
    oC0_.w = _e123.wwww.w;
    let _e129 = oC0_;
    return Output(_e129);
}
