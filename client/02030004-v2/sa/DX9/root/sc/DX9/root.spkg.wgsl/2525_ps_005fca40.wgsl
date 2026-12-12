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
    r0_.w = _e4.wwww.w;
    let _e10 = v0_;
    let _e13 = r0_;
    let _e17 = c[3];
    r0_ = ((_e10.wwww * _e13.wwww) + _e17.wwww);
    let _e23 = r0_;
    let _e28 = c[1];
    r1_.x = (-(_e23.wwww) + _e28.xxxx).x;
    let _e35 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e35.xxxx >= vec4(0f)));
    let _e55 = r1_;
    if ((((_e55.x < 0f) || (_e55.y < 0f)) || (_e55.z < 0f)) || (_e55.w < 0f)) {
        discard;
    }
    let _e69 = r0_;
    oC0_ = _e69;
    let _e72 = oC0_;
    return Output(_e72);
}
