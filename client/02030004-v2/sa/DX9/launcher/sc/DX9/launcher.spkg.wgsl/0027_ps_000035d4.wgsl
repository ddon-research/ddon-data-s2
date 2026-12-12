struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @location(1) out_8_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> oC0_: vec4<f32>;
var<private> oC1_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    oC0_ = _e3;
    let _e6 = v0_;
    oC1_ = _e6;
    let _e9 = oC0_;
    let _e11 = oC1_;
    return Output(_e9, _e11);
}
