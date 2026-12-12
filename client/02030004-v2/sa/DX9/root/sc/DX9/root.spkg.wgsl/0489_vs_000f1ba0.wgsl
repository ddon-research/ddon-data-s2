struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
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
    o1_.x = vec4(dot(_e29.xyz, _e31.xyz)).x;
    let _e41 = c[6];
    let _e43 = r0_;
    o1_.y = vec4(dot(_e41.xyz, _e43.xyz)).y;
    let _e53 = c[7];
    let _e55 = r0_;
    o1_.z = vec4(dot(_e53.xyz, _e55.xyz)).z;
    let _e64 = v0_;
    r0_ = ((_e64.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e83 = c[6];
    let _e85 = r0_;
    r1_.x = vec4(dot(_e83, _e85)).x;
    let _e92 = r1_;
    let _e96 = c[2];
    r1_ = (_e92.xxxx * _e96);
    let _e101 = c[5];
    let _e103 = r0_;
    r2_.x = vec4(dot(_e101, _e103)).x;
    let _e111 = c[7];
    let _e113 = r0_;
    r0_.x = vec4(dot(_e111, _e113)).x;
    let _e120 = r2_;
    let _e124 = c[1];
    let _e126 = r1_;
    r1_ = ((_e120.xxxx * _e124) + _e126);
    let _e131 = r0_;
    let _e135 = c[3];
    let _e137 = r1_;
    r0_ = ((_e131.xxxx * _e135) + _e137);
    let _e142 = r0_;
    let _e145 = c[4];
    r0_ = (_e142 + _e145);
    let _e150 = c[8];
    let _e153 = r0_;
    let _e157 = r0_;
    o0_.x = ((_e150.xxxx * -(_e153.wwww)) + _e157.xxxx).x;
    let _e166 = c[8];
    let _e169 = r0_;
    let _e172 = r0_;
    o0_.y = ((_e166.yyyy * _e169.wwww) + _e172.yyyy).y;
    let _e180 = r0_;
    o0_.z = _e180.z;
    o0_.w = _e180.w;
    o1_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e196 = o0_;
    let _e198 = o1_;
    return Output(_e196, _e198);
}
