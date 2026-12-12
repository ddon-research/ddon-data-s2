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
    let _e21 = r0_;
    let _e24 = v0_;
    r1_ = mix(_e24.wwww, _e21.xxxx, _e18.wwww);
    let _e29 = r1_;
    let _e34 = c[1];
    r0_.x = (-(_e29.wwww) + _e34.xxxx).x;
    let _e41 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e41.xxxx >= vec4(0f)));
    let _e61 = r0_;
    if ((((_e61.x < 0f) || (_e61.y < 0f)) || (_e61.z < 0f)) || (_e61.w < 0f)) {
        discard;
    }
    let _e75 = r1_;
    oC0_ = _e75;
    let _e78 = oC0_;
    return Output(_e78);
}
