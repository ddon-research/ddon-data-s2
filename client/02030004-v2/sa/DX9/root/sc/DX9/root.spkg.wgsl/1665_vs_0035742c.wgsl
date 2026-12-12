struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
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
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o3_: vec4<f32>;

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
    let _e169 = c[6];
    let _e171 = r0_;
    r1_.x = vec4(dot(_e169, _e171)).x;
    let _e178 = r1_;
    let _e182 = c[2];
    r1_ = (_e178.xxxx * _e182);
    let _e187 = c[5];
    let _e189 = r0_;
    r2_.x = vec4(dot(_e187, _e189)).x;
    let _e197 = c[7];
    let _e199 = r0_;
    r0_.x = vec4(dot(_e197, _e199)).x;
    let _e206 = r2_;
    let _e210 = c[1];
    let _e212 = r1_;
    r1_ = ((_e206.xxxx * _e210) + _e212);
    let _e217 = r0_;
    let _e221 = c[3];
    let _e223 = r1_;
    r0_ = ((_e217.xxxx * _e221) + _e223);
    let _e228 = r0_;
    let _e231 = c[4];
    r0_ = (_e228 + _e231);
    let _e236 = c[9];
    let _e239 = r0_;
    let _e243 = r0_;
    o0_.x = ((_e236.xxxx * -(_e239.wwww)) + _e243.xxxx).x;
    let _e252 = c[9];
    let _e255 = r0_;
    let _e258 = r0_;
    o0_.y = ((_e252.yyyy * _e255.wwww) + _e258.yyyy).y;
    let _e266 = r0_;
    let _e270 = c[8];
    o0_.z = (_e266.zzzz + _e270.zzzz).z;
    let _e277 = r0_;
    o0_.w = _e277.wwww.w;
    let _e283 = r0_;
    let _e284 = _e283.zwzw;
    o1_.x = _e284.x;
    o1_.y = _e284.y;
    let _e291 = v2_;
    o2_.w = _e291.wwww.w;
    let _e297 = v1_;
    o3_.x = _e297.x;
    o3_.y = _e297.y;
    let _e304 = v3_;
    let _e305 = _e304.xyxy;
    o3_.z = _e305.z;
    o3_.w = _e305.w;
    let _e312 = o0_;
    let _e314 = o1_;
    let _e316 = o2_;
    let _e318 = o3_;
    return Output(_e312, _e314, _e316, _e318);
}
