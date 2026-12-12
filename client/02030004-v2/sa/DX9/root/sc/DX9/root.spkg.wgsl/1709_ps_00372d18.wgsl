struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_.x = vec4((1f / _e3.yyyy.w)).x;
    let _e13 = r0_;
    let _e16 = v0_;
    r0_.x = (_e13.xxxx * _e16.xxxx).x;
    let _e23 = r0_;
    let _e25 = dpdx(_e23.xxxx);
    r0_.y = _e25.y;
    let _e30 = r0_;
    let _e32 = dpdy(_e30.xxxx);
    r0_.z = _e32.z;
    let _e37 = r0_;
    let _e41 = r0_;
    r0_.y = (abs(_e37.zzzz) + abs(_e41.yyyy)).y;
    let _e49 = r0_;
    let _e53 = c[1];
    let _e56 = r0_;
    r0_.x = ((_e49.yyyy * _e53.yyyy) + _e56.xxxx).x;
    let _e64 = r0_;
    let _e67 = r0_;
    oC0_.y = (_e64.xxxx * _e67.xxxx).y;
    let _e74 = r0_;
    oC0_.x = _e74.xxxx.x;
    let _e84 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e84.z;
    oC0_.w = _e84.w;
    let _e91 = oC0_;
    return Output(_e91);
}
