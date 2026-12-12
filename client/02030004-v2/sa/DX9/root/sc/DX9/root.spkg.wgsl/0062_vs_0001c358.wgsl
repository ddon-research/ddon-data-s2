struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o3_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e22 = ((_e7.xyxw * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyzw) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzyw);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e34 = c[8];
    o3_.x = vec4(dot(_e31.xyz, _e34.xyww.xyz)).x;
    let _e44 = r0_;
    let _e47 = c[9];
    o3_.y = vec4(dot(_e44.xyz, _e47.xyww.xyz)).y;
    let _e63 = v2_;
    let _e65 = (vec4<f32>(1.001f, 1f, 0f, 2.2f).xxxx + -(_e63));
    r0_.x = _e65.x;
    r0_.y = _e65.y;
    r0_.z = _e65.z;
    let _e74 = r0_;
    r0_.x = vec4((1f / _e74.xxxx.w)).x;
    let _e84 = r0_;
    let _e87 = v2_;
    r0_.x = (_e84.xxxx * _e87.xxxx).x;
    let _e94 = r0_;
    r1_.x = vec4(log2(abs(_e94.xxxx.w))).x;
    let _e104 = r0_;
    r0_.x = vec4((1f / _e104.yyyy.w)).x;
    let _e114 = r0_;
    r0_.y = vec4((1f / _e114.zzzz.w)).y;
    let _e124 = r0_;
    let _e126 = v2_;
    let _e128 = (_e124 * _e126.yzzw);
    r0_.x = _e128.x;
    r0_.y = _e128.y;
    let _e135 = r0_;
    r1_.z = vec4(log2(abs(_e135.yyyy.w))).z;
    let _e145 = r0_;
    r1_.y = vec4(log2(abs(_e145.xxxx.w))).y;
    let _e155 = r1_;
    let _e162 = (_e155 * vec4<f32>(1.001f, 1f, 0f, 2.2f).wwww);
    r0_.x = _e162.x;
    r0_.y = _e162.y;
    r0_.z = _e162.z;
    let _e171 = r0_;
    o2_.x = vec4(exp2(_e171.xxxx.w)).x;
    let _e180 = r0_;
    o2_.y = vec4(exp2(_e180.yyyy.w)).y;
    let _e189 = r0_;
    o2_.z = vec4(exp2(_e189.zzzz.w)).z;
    let _e198 = v0_;
    r0_ = ((_e198.xyzx * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyyz) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzy);
    let _e217 = c[6];
    let _e219 = r0_;
    r1_.x = vec4(dot(_e217, _e219)).x;
    let _e226 = r1_;
    let _e230 = c[2];
    r1_ = (_e226.xxxx * _e230);
    let _e235 = c[5];
    let _e237 = r0_;
    r2_.x = vec4(dot(_e235, _e237)).x;
    let _e245 = c[7];
    let _e247 = r0_;
    r0_.x = vec4(dot(_e245, _e247)).x;
    let _e254 = r2_;
    let _e258 = c[1];
    let _e260 = r1_;
    r1_ = ((_e254.xxxx * _e258) + _e260);
    let _e265 = r0_;
    let _e269 = c[3];
    let _e271 = r1_;
    r0_ = ((_e265.xxxx * _e269) + _e271);
    let _e276 = r0_;
    let _e279 = c[4];
    r0_ = (_e276 + _e279);
    let _e284 = c[11];
    let _e287 = r0_;
    let _e291 = r0_;
    o0_.x = ((_e284.xxxx * -(_e287.wwww)) + _e291.xxxx).x;
    let _e300 = c[11];
    let _e303 = r0_;
    let _e306 = r0_;
    o0_.y = ((_e300.yyyy * _e303.wwww) + _e306.yyyy).y;
    let _e314 = r0_;
    let _e318 = c[10];
    o0_.z = (_e314.zzzz + _e318.zzzz).z;
    let _e325 = r0_;
    o0_.w = _e325.wwww.w;
    let _e331 = r0_;
    let _e332 = _e331.zwzw;
    o1_.x = _e332.x;
    o1_.y = _e332.y;
    let _e339 = v2_;
    o2_.w = _e339.wwww.w;
    let _e345 = v1_;
    let _e346 = _e345.xyxy;
    o3_.z = _e346.z;
    o3_.w = _e346.w;
    let _e353 = o0_;
    let _e355 = o1_;
    let _e357 = o2_;
    let _e359 = o3_;
    return Output(_e353, _e355, _e357, _e359);
}
