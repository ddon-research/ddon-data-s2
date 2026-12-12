struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> oC0_: vec4<f32>;

@fragment 
fn main() -> Output {
    oC0_ = vec4<f32>(1f, 0f, 0f, 0f).xyyx;
    let _e8 = oC0_;
    return Output(_e8);
}
