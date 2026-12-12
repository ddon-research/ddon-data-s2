struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e7 = v0_;
    r0_.x = (_e4.xxxx + -(_e7.wwww)).x;
    let _e15 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e15.xxxx >= vec4(0f)));
    let _e35 = r0_;
    if ((((_e35.x < 0f) || (_e35.y < 0f)) || (_e35.z < 0f)) || (_e35.w < 0f)) {
        discard;
    }
    let _e50 = c[1];
    let _e53 = v0_;
    let _e54 = (_e50.xxxx * _e53);
    r0_.x = _e54.x;
    r0_.y = _e54.y;
    r0_.z = _e54.z;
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
    let _e123 = v0_;
    oC0_.w = _e123.wwww.w;
    let _e129 = oC0_;
    return Output(_e129);
}
