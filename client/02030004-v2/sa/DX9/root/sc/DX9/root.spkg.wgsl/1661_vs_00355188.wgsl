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
var<private> v3_: vec4<f32>;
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
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e15 = v2_;
    let _e17 = (vec4<f32>(1.001f, 1f, 0f, 2.2f).xxxx + -(_e15));
    r0_.x = _e17.x;
    r0_.y = _e17.y;
    r0_.z = _e17.z;
    let _e26 = r0_;
    r0_.x = vec4((1f / _e26.xxxx.w)).x;
    let _e36 = r0_;
    let _e39 = v2_;
    r0_.x = (_e36.xxxx * _e39.xxxx).x;
    let _e46 = r0_;
    r1_.x = vec4(log2(abs(_e46.xxxx.w))).x;
    let _e56 = r0_;
    r0_.x = vec4((1f / _e56.yyyy.w)).x;
    let _e66 = r0_;
    r0_.y = vec4((1f / _e66.zzzz.w)).y;
    let _e76 = r0_;
    let _e78 = v2_;
    let _e80 = (_e76 * _e78.yzzw);
    r0_.x = _e80.x;
    r0_.y = _e80.y;
    let _e87 = r0_;
    r1_.z = vec4(log2(abs(_e87.yyyy.w))).z;
    let _e97 = r0_;
    r1_.y = vec4(log2(abs(_e97.xxxx.w))).y;
    let _e107 = r1_;
    let _e114 = (_e107 * vec4<f32>(1.001f, 1f, 0f, 2.2f).wwww);
    r0_.x = _e114.x;
    r0_.y = _e114.y;
    r0_.z = _e114.z;
    let _e123 = r0_;
    o2_.x = vec4(exp2(_e123.xxxx.w)).x;
    let _e132 = r0_;
    o2_.y = vec4(exp2(_e132.yyyy.w)).y;
    let _e141 = r0_;
    o2_.z = vec4(exp2(_e141.zzzz.w)).z;
    let _e150 = v0_;
    r0_ = ((_e150.xyzx * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyyz) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzy);
    let _e169 = c[5];
    let _e171 = r0_;
    r1_.x = vec4(dot(_e169, _e171)).x;
    let _e179 = c[6];
    let _e181 = r0_;
    r1_.y = vec4(dot(_e179, _e181)).y;
    let _e189 = c[7];
    let _e191 = r0_;
    r1_.z = vec4(dot(_e189, _e191)).z;
    let _e199 = c[9];
    r0_.y = _e199.y;
    r0_.z = _e199.z;
    r0_.w = _e199.w;
    let _e208 = r0_;
    let _e212 = c[10];
    let _e215 = r1_;
    let _e217 = ((_e208.yzww * _e212.xxxx) + _e215);
    r0_.x = _e217.x;
    r0_.y = _e217.y;
    r0_.z = _e217.z;
    let _e226 = r0_;
    let _e230 = c[2];
    r1_ = (_e226.yyyy * _e230);
    let _e234 = r0_;
    let _e238 = c[1];
    let _e240 = r1_;
    r1_ = ((_e234.xxxx * _e238) + _e240);
    let _e245 = r0_;
    let _e249 = c[3];
    let _e251 = r1_;
    r1_ = ((_e245.zzzz * _e249) + _e251);
    let _e256 = r0_;
    o3_.x = _e256.x;
    o3_.y = _e256.y;
    o3_.z = _e256.z;
    let _e265 = r1_;
    let _e268 = c[4];
    r0_ = (_e265 + _e268);
    let _e273 = c[8];
    let _e276 = r0_;
    let _e280 = r0_;
    o0_.x = ((_e273.xxxx * -(_e276.wwww)) + _e280.xxxx).x;
    let _e289 = c[8];
    let _e292 = r0_;
    let _e295 = r0_;
    o0_.y = ((_e289.yyyy * _e292.wwww) + _e295.yyyy).y;
    let _e303 = r0_;
    o0_.z = _e303.z;
    o0_.w = _e303.w;
    let _e310 = r0_;
    let _e311 = _e310.zwzw;
    o1_.x = _e311.x;
    o1_.y = _e311.y;
    let _e318 = v2_;
    o2_.w = _e318.wwww.w;
    o3_.w = vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzz.w;
    let _e333 = v1_;
    o4_.x = _e333.x;
    o4_.y = _e333.y;
    let _e340 = v3_;
    let _e341 = _e340.xyxy;
    o4_.z = _e341.z;
    o4_.w = _e341.w;
    let _e348 = o0_;
    let _e350 = o1_;
    let _e352 = o2_;
    let _e354 = o3_;
    let _e356 = o4_;
    return Output(_e348, _e350, _e352, _e354, _e356);
}
