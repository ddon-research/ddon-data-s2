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
    let _e4 = c[1];
    let _e7 = v0_;
    r0_.x = (_e4.xxxx + -(_e7.wwww)).x;
    let _e15 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e15.xxxx >= vec4(0f)));
    let _e35 = r0_;
    if ((((_e35.x < 0f) || (_e35.y < 0f)) || (_e35.z < 0f)) || (_e35.w < 0f)) {
        discard;
    }
    let _e49 = v0_;
    oC0_ = _e49.wwww;
    let _e53 = oC0_;
    return Output(_e53);
}
