struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o7_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e21 = ((_e7 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e21.x;
    r0_.y = _e21.y;
    r0_.z = _e21.z;
    let _e31 = c[5];
    let _e33 = r0_;
    r1_.x = vec4(dot(_e31.xyz, _e33.xyz)).x;
    let _e43 = c[6];
    let _e45 = r0_;
    r1_.y = vec4(dot(_e43.xyz, _e45.xyz)).y;
    let _e55 = c[7];
    let _e57 = r0_;
    r1_.z = vec4(dot(_e55.xyz, _e57.xyz)).z;
    let _e66 = r1_;
    let _e68 = r1_;
    r0_.x = vec4(dot(_e66.xyz, _e68.xyz)).x;
    let _e77 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e77.xxxx.w))).x;
    let _e87 = r0_;
    let _e90 = r1_;
    let _e91 = (_e87.xxxx * _e90);
    o2_.x = _e91.x;
    o2_.y = _e91.y;
    o2_.z = _e91.z;
    let _e100 = v0_;
    r0_ = ((_e100.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e119 = c[6];
    let _e121 = r0_;
    r1_.y = vec4(dot(_e119, _e121)).y;
    let _e128 = r1_;
    let _e132 = c[2];
    r2_ = (_e128.yyyy * _e132);
    let _e137 = c[5];
    let _e139 = r0_;
    r1_.x = vec4(dot(_e137, _e139)).x;
    let _e147 = c[7];
    let _e149 = r0_;
    r1_.z = vec4(dot(_e147, _e149)).z;
    let _e156 = r1_;
    let _e160 = c[1];
    let _e162 = r2_;
    r0_ = ((_e156.xxxx * _e160) + _e162);
    let _e167 = r1_;
    o3_.x = _e167.x;
    o3_.y = _e167.y;
    o3_.z = _e167.z;
    let _e176 = r1_;
    let _e180 = c[3];
    let _e182 = r0_;
    r0_ = ((_e176.zzzz * _e180) + _e182);
    let _e187 = r0_;
    let _e190 = c[4];
    r0_ = (_e187 + _e190);
    let _e195 = c[8];
    let _e198 = r0_;
    let _e202 = r0_;
    o0_.x = ((_e195.xxxx * -(_e198.wwww)) + _e202.xxxx).x;
    let _e211 = c[8];
    let _e214 = r0_;
    let _e217 = r0_;
    o0_.y = ((_e211.yyyy * _e214.wwww) + _e217.yyyy).y;
    let _e225 = r0_;
    o0_.z = _e225.z;
    o0_.w = _e225.w;
    let _e232 = r0_;
    let _e233 = _e232.zwzw;
    o1_.x = _e233.x;
    o1_.y = _e233.y;
    o2_.w = vec4<f32>(2f, -1f, 1f, 0f).zzzz.w;
    o3_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o4_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    let _e272 = v2_;
    o6_ = _e272.xyxy;
    let _e276 = v2_;
    o7_ = _e276.xyxy;
    let _e280 = o0_;
    let _e282 = o1_;
    let _e284 = o2_;
    let _e286 = o3_;
    let _e288 = o4_;
    let _e290 = o5_;
    let _e292 = o6_;
    let _e294 = o7_;
    return Output(_e280, _e282, _e284, _e286, _e288, _e290, _e292, _e294);
}
