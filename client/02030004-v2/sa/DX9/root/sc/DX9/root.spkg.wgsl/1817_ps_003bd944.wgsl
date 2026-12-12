struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    r0_.x = vec4((1f / _e5.yyyy.w)).x;
    let _e15 = r0_;
    let _e18 = v0_;
    r0_.x = (_e15.xxxx * _e18.xxxx).x;
    let _e25 = r0_;
    let _e27 = dpdx(_e25.xxxx);
    r0_.y = _e27.y;
    let _e32 = r0_;
    let _e34 = dpdy(_e32.xxxx);
    r0_.z = _e34.z;
    let _e39 = r0_;
    let _e43 = r0_;
    r0_.y = (abs(_e39.zzzz) + abs(_e43.yyyy)).y;
    let _e51 = r0_;
    let _e55 = c[1];
    let _e58 = r0_;
    r0_.x = ((_e51.yyyy * _e55.yyyy) + _e58.xxxx).x;
    let _e67 = c[2];
    let _e70 = v1_;
    let _e73 = (_e67.xxyz + -(_e70.xxyz));
    r0_.y = _e73.y;
    r0_.z = _e73.z;
    r0_.w = _e73.w;
    let _e82 = r0_;
    let _e85 = r0_;
    r0_.y = vec4(dot(_e82.yzww.xyz, _e85.yzww.xyz)).y;
    let _e95 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e95.yyyy.w))).y;
    let _e105 = r0_;
    r0_.y = vec4((1f / _e105.yyyy.w)).y;
    let _e115 = r0_;
    let _e119 = c[2];
    r0_.y = (_e115.yyyy * _e119.wwww).y;
    let _e126 = r0_;
    let _e130 = c[3];
    r0_.y = (_e126.yyyy * _e130.yyyy).y;
    let _e137 = r0_;
    let _e141 = c[3];
    let _e144 = r0_;
    r0_.x = ((_e137.xxxx * _e141.xxxx) + _e144.yyyy).x;
    let _e152 = r0_;
    let _e155 = r0_;
    oC0_.y = (_e152.xxxx * _e155.xxxx).y;
    let _e162 = r0_;
    oC0_.x = _e162.xxxx.x;
    let _e172 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e172.z;
    oC0_.w = _e172.w;
    let _e179 = oC0_;
    return Output(_e179);
}
