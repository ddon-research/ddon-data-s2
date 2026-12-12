struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v1_;
    let _e23 = ((_e9 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    r0_.z = _e23.z;
    let _e33 = c[5];
    let _e35 = r0_;
    r1_.x = vec4(dot(_e33.xyz, _e35.xyz)).x;
    let _e45 = c[6];
    let _e47 = r0_;
    r1_.y = vec4(dot(_e45.xyz, _e47.xyz)).y;
    let _e57 = c[7];
    let _e59 = r0_;
    r1_.z = vec4(dot(_e57.xyz, _e59.xyz)).z;
    let _e68 = r1_;
    let _e70 = r1_;
    r0_.x = vec4(dot(_e68.xyz, _e70.xyz)).x;
    let _e79 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e79.xxxx.w))).x;
    let _e89 = r0_;
    let _e92 = r1_;
    let _e93 = (_e89.xxxx * _e92);
    o1_.x = _e93.x;
    o1_.y = _e93.y;
    o1_.z = _e93.z;
    let _e102 = v0_;
    r0_ = ((_e102.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e121 = c[6];
    let _e123 = r0_;
    r1_.x = vec4(dot(_e121, _e123)).x;
    let _e130 = r1_;
    let _e134 = c[2];
    r1_ = (_e130.xxxx * _e134);
    let _e139 = c[5];
    let _e141 = r0_;
    r2_.x = vec4(dot(_e139, _e141)).x;
    let _e149 = c[7];
    let _e151 = r0_;
    r0_.x = vec4(dot(_e149, _e151)).x;
    let _e158 = r2_;
    let _e162 = c[1];
    let _e164 = r1_;
    r1_ = ((_e158.xxxx * _e162) + _e164);
    let _e169 = r0_;
    let _e173 = c[3];
    let _e175 = r1_;
    r0_ = ((_e169.xxxx * _e173) + _e175);
    let _e180 = r0_;
    let _e183 = c[4];
    r0_ = (_e180 + _e183);
    let _e188 = c[8];
    let _e191 = r0_;
    let _e195 = r0_;
    o0_.x = ((_e188.xxxx * -(_e191.wwww)) + _e195.xxxx).x;
    let _e204 = c[8];
    let _e207 = r0_;
    let _e210 = r0_;
    o0_.y = ((_e204.yyyy * _e207.wwww) + _e210.yyyy).y;
    let _e218 = r0_;
    o0_.z = _e218.z;
    o0_.w = _e218.w;
    let _e225 = v1_;
    o1_.w = _e225.wwww.w;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o3_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    let _e245 = v2_;
    o4_.x = _e245.x;
    o4_.y = _e245.y;
    let _e252 = v3_;
    let _e253 = _e252.xyxy;
    o4_.z = _e253.z;
    o4_.w = _e253.w;
    let _e260 = v2_;
    o5_ = _e260;
    let _e263 = o0_;
    let _e265 = o1_;
    let _e267 = o2_;
    let _e269 = o3_;
    let _e271 = o4_;
    let _e273 = o5_;
    return Output(_e263, _e265, _e267, _e269, _e271, _e273);
}
