struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e19 = ((_e5 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e19.x;
    r0_.y = _e19.y;
    r0_.z = _e19.z;
    let _e29 = c[5];
    let _e31 = r0_;
    r1_.x = vec4(dot(_e29.xyz, _e31.xyz)).x;
    let _e41 = c[6];
    let _e43 = r0_;
    r1_.y = vec4(dot(_e41.xyz, _e43.xyz)).y;
    let _e53 = c[7];
    let _e55 = r0_;
    r1_.z = vec4(dot(_e53.xyz, _e55.xyz)).z;
    let _e64 = r1_;
    let _e66 = r1_;
    r0_.x = vec4(dot(_e64.xyz, _e66.xyz)).x;
    let _e75 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e75.xxxx.w))).x;
    let _e85 = r0_;
    let _e88 = r1_;
    let _e89 = (_e85.xxxx * _e88);
    o1_.x = _e89.x;
    o1_.y = _e89.y;
    o1_.z = _e89.z;
    let _e98 = v0_;
    r0_ = ((_e98.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e117 = c[6];
    let _e119 = r0_;
    r1_.x = vec4(dot(_e117, _e119)).x;
    let _e126 = r1_;
    let _e130 = c[2];
    r1_ = (_e126.xxxx * _e130);
    let _e135 = c[5];
    let _e137 = r0_;
    r2_.x = vec4(dot(_e135, _e137)).x;
    let _e145 = c[7];
    let _e147 = r0_;
    r0_.x = vec4(dot(_e145, _e147)).x;
    let _e154 = r2_;
    let _e158 = c[1];
    let _e160 = r1_;
    r1_ = ((_e154.xxxx * _e158) + _e160);
    let _e165 = r0_;
    let _e169 = c[3];
    let _e171 = r1_;
    r0_ = ((_e165.xxxx * _e169) + _e171);
    let _e176 = r0_;
    let _e179 = c[4];
    r0_ = (_e176 + _e179);
    let _e184 = c[8];
    let _e187 = r0_;
    let _e191 = r0_;
    o0_.x = ((_e184.xxxx * -(_e187.wwww)) + _e191.xxxx).x;
    let _e200 = c[8];
    let _e203 = r0_;
    let _e206 = r0_;
    o0_.y = ((_e200.yyyy * _e203.wwww) + _e206.yyyy).y;
    let _e214 = r0_;
    o0_.z = _e214.z;
    o0_.w = _e214.w;
    let _e221 = v1_;
    o1_.w = _e221.wwww.w;
    let _e227 = o0_;
    let _e229 = o1_;
    return Output(_e227, _e229);
}
