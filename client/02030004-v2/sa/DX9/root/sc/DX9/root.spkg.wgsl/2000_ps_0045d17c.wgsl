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
    r0_.x = vec4(dot(_e17.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e32 = c[4];
    let _e35 = r0_;
    let _e38 = r0_;
    r1_ = mix(_e38.wwww, _e35.xxxx, _e32.wwww);
    let _e43 = r1_;
    let _e48 = c[1];
    r0_.x = (-(_e43.wwww) + _e48.xxxx).x;
    let _e55 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e55.xxxx >= vec4(0f)));
    let _e75 = r0_;
    if ((((_e75.x < 0f) || (_e75.y < 0f)) || (_e75.z < 0f)) || (_e75.w < 0f)) {
        discard;
    }
    let _e89 = r1_;
    oC0_ = _e89;
    let _e92 = oC0_;
    return Output(_e92);
}
