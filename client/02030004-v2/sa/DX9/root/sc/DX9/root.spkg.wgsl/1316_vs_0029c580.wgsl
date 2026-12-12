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
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;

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
    r1_.x = vec4(dot(_e119, _e121)).x;
    let _e128 = r1_;
    let _e132 = c[2];
    r1_ = (_e128.xxxx * _e132);
    let _e137 = c[5];
    let _e139 = r0_;
    r2_.x = vec4(dot(_e137, _e139)).x;
    let _e147 = c[7];
    let _e149 = r0_;
    r0_.x = vec4(dot(_e147, _e149)).x;
    let _e156 = r2_;
    let _e160 = c[1];
    let _e162 = r1_;
    r1_ = ((_e156.xxxx * _e160) + _e162);
    let _e167 = r0_;
    let _e171 = c[3];
    let _e173 = r1_;
    r0_ = ((_e167.xxxx * _e171) + _e173);
    let _e178 = r0_;
    let _e181 = c[4];
    r0_ = (_e178 + _e181);
    let _e186 = c[8];
    let _e189 = r0_;
    let _e193 = r0_;
    o0_.x = ((_e186.xxxx * -(_e189.wwww)) + _e193.xxxx).x;
    let _e202 = c[8];
    let _e205 = r0_;
    let _e208 = r0_;
    o0_.y = ((_e202.yyyy * _e205.wwww) + _e208.yyyy).y;
    let _e216 = r0_;
    o0_.z = _e216.z;
    o0_.w = _e216.w;
    o1_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    let _e230 = v1_;
    o2_.w = _e230.wwww.w;
    o3_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o4_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    let _e250 = v2_;
    o5_ = _e250.xyxy;
    let _e254 = o0_;
    let _e256 = o1_;
    let _e258 = o2_;
    let _e260 = o3_;
    let _e262 = o4_;
    let _e264 = o5_;
    return Output(_e254, _e256, _e258, _e260, _e262, _e264);
}
