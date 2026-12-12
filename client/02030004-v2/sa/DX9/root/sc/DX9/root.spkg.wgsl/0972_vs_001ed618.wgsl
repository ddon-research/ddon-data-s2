struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
    @location(8) out_6_8_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o7_: vec4<f32>;
var<private> o8_: vec4<f32>;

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
    let _e119 = c[5];
    let _e121 = r0_;
    r1_.x = vec4(dot(_e119, _e121)).x;
    let _e129 = c[6];
    let _e131 = r0_;
    r1_.y = vec4(dot(_e129, _e131)).y;
    let _e139 = c[7];
    let _e141 = r0_;
    r1_.z = vec4(dot(_e139, _e141)).z;
    let _e148 = r1_;
    let _e151 = c[9];
    let _e153 = (_e148 + -(_e151));
    r0_.x = _e153.x;
    r0_.y = _e153.y;
    r0_.z = _e153.z;
    let _e162 = r0_;
    let _e164 = r0_;
    r0_.w = vec4(dot(_e162.xyz, _e164.xyz)).w;
    let _e173 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e173.wwww.w))).w;
    let _e183 = r0_;
    let _e186 = r0_;
    let _e187 = (_e183.wwww * _e186);
    o6_.x = _e187.x;
    o6_.y = _e187.y;
    o6_.z = _e187.z;
    let _e196 = r1_;
    let _e200 = c[2];
    r0_ = (_e196.yyyy * _e200);
    let _e204 = r1_;
    o3_.x = _e204.x;
    o3_.y = _e204.y;
    o3_.z = _e204.z;
    let _e213 = r1_;
    let _e217 = c[1];
    let _e219 = r0_;
    r0_ = ((_e213.xxxx * _e217) + _e219);
    let _e224 = r1_;
    let _e228 = c[3];
    let _e230 = r0_;
    r0_ = ((_e224.zzzz * _e228) + _e230);
    let _e235 = r0_;
    let _e238 = c[4];
    r0_ = (_e235 + _e238);
    let _e243 = c[8];
    let _e246 = r0_;
    let _e250 = r0_;
    o0_.x = ((_e243.xxxx * -(_e246.wwww)) + _e250.xxxx).x;
    let _e259 = c[8];
    let _e262 = r0_;
    let _e265 = r0_;
    o0_.y = ((_e259.yyyy * _e262.wwww) + _e265.yyyy).y;
    let _e273 = r0_;
    o0_.z = _e273.z;
    o0_.w = _e273.w;
    let _e280 = r0_;
    let _e281 = _e280.zwzw;
    o1_.x = _e281.x;
    o1_.y = _e281.y;
    o2_.w = vec4<f32>(2f, -1f, 1f, 0f).zzzz.w;
    o3_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o4_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    o6_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e329 = v2_;
    o7_ = _e329.xyxy;
    let _e333 = v2_;
    o8_ = _e333.xyxy;
    let _e337 = o0_;
    let _e339 = o1_;
    let _e341 = o2_;
    let _e343 = o3_;
    let _e345 = o4_;
    let _e347 = o5_;
    let _e349 = o6_;
    let _e351 = o7_;
    let _e353 = o8_;
    return Output(_e337, _e339, _e341, _e343, _e345, _e347, _e349, _e351, _e353);
}
