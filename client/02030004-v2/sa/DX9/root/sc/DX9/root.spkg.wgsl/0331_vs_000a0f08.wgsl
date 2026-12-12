struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e13 = v2_;
    let _e15 = (vec4<f32>(1.001f, 1f, 0f, 2.2f).xxxx + -(_e13));
    r0_.x = _e15.x;
    r0_.y = _e15.y;
    r0_.z = _e15.z;
    let _e24 = r0_;
    r0_.x = vec4((1f / _e24.xxxx.w)).x;
    let _e34 = r0_;
    let _e37 = v2_;
    r0_.x = (_e34.xxxx * _e37.xxxx).x;
    let _e44 = r0_;
    r1_.x = vec4(log2(abs(_e44.xxxx.w))).x;
    let _e54 = r0_;
    r0_.x = vec4((1f / _e54.yyyy.w)).x;
    let _e64 = r0_;
    r0_.y = vec4((1f / _e64.zzzz.w)).y;
    let _e74 = r0_;
    let _e76 = v2_;
    let _e78 = (_e74 * _e76.yzzw);
    r0_.x = _e78.x;
    r0_.y = _e78.y;
    let _e85 = r0_;
    r1_.z = vec4(log2(abs(_e85.yyyy.w))).z;
    let _e95 = r0_;
    r1_.y = vec4(log2(abs(_e95.xxxx.w))).y;
    let _e105 = r1_;
    let _e112 = (_e105 * vec4<f32>(1.001f, 1f, 0f, 2.2f).wwww);
    r0_.x = _e112.x;
    r0_.y = _e112.y;
    r0_.z = _e112.z;
    let _e121 = r0_;
    o2_.x = vec4(exp2(_e121.xxxx.w)).x;
    let _e130 = r0_;
    o2_.y = vec4(exp2(_e130.yyyy.w)).y;
    let _e139 = r0_;
    o2_.z = vec4(exp2(_e139.zzzz.w)).z;
    let _e148 = v0_;
    r0_ = ((_e148.xyzx * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyyz) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzy);
    let _e167 = c[5];
    let _e169 = r0_;
    r1_.x = vec4(dot(_e167, _e169)).x;
    let _e177 = c[6];
    let _e179 = r0_;
    r1_.y = vec4(dot(_e177, _e179)).y;
    let _e187 = c[7];
    let _e189 = r0_;
    r1_.z = vec4(dot(_e187, _e189)).z;
    let _e197 = c[9];
    r0_.y = _e197.y;
    r0_.z = _e197.z;
    r0_.w = _e197.w;
    let _e206 = r0_;
    let _e210 = c[10];
    let _e213 = r1_;
    let _e215 = ((_e206.yzww * _e210.xxxx) + _e213);
    r0_.x = _e215.x;
    r0_.y = _e215.y;
    r0_.z = _e215.z;
    let _e224 = r0_;
    let _e228 = c[2];
    r1_ = (_e224.yyyy * _e228);
    let _e232 = r0_;
    let _e236 = c[1];
    let _e238 = r1_;
    r1_ = ((_e232.xxxx * _e236) + _e238);
    let _e243 = r0_;
    let _e247 = c[3];
    let _e249 = r1_;
    r1_ = ((_e243.zzzz * _e247) + _e249);
    let _e254 = r0_;
    o3_.x = _e254.x;
    o3_.y = _e254.y;
    o3_.z = _e254.z;
    let _e263 = r1_;
    let _e266 = c[4];
    r0_ = (_e263 + _e266);
    let _e271 = c[8];
    let _e274 = r0_;
    let _e278 = r0_;
    o0_.x = ((_e271.xxxx * -(_e274.wwww)) + _e278.xxxx).x;
    let _e287 = c[8];
    let _e290 = r0_;
    let _e293 = r0_;
    o0_.y = ((_e287.yyyy * _e290.wwww) + _e293.yyyy).y;
    let _e301 = r0_;
    o0_.z = _e301.z;
    o0_.w = _e301.w;
    let _e308 = r0_;
    let _e309 = _e308.zwzw;
    o1_.x = _e309.x;
    o1_.y = _e309.y;
    let _e316 = v2_;
    o2_.w = _e316.wwww.w;
    o3_.w = vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzz.w;
    let _e331 = v1_;
    o4_ = _e331.xyxy;
    let _e335 = o0_;
    let _e337 = o1_;
    let _e339 = o2_;
    let _e341 = o3_;
    let _e343 = o4_;
    return Output(_e335, _e337, _e339, _e341, _e343);
}
