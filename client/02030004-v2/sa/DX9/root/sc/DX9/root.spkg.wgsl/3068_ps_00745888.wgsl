struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_.x = vec4(dot(_e3.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e18 = c[2];
    let _e20 = r0_;
    let _e23 = v0_;
    r1_ = mix(_e23, _e20.xxxx, _e18);
    let _e27 = r1_;
    let _e32 = c[1];
    r0_.x = (-(_e27.wwww) + _e32.xxxx).x;
    let _e39 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e39.xxxx >= vec4(0f)));
    let _e59 = r0_;
    if ((((_e59.x < 0f) || (_e59.y < 0f)) || (_e59.z < 0f)) || (_e59.w < 0f)) {
        discard;
    }
    let _e73 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e73.xxxx.w))).x;
    let _e83 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e83.yyyy.w))).y;
    let _e93 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e93.zzzz.w))).z;
    let _e103 = r0_;
    oC0_.x = vec4((1f / _e103.xxxx.w)).x;
    let _e113 = r0_;
    oC0_.y = vec4((1f / _e113.yyyy.w)).y;
    let _e123 = r0_;
    oC0_.z = vec4((1f / _e123.zzzz.w)).z;
    let _e133 = r1_;
    oC0_.w = _e133.wwww.w;
    let _e139 = oC0_;
    return Output(_e139);
}
