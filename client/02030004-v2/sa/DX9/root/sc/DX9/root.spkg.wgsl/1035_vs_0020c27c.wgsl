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
var<private> r2_: vec4<f32>;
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
    let _e169 = c[6];
    let _e171 = r0_;
    r1_.y = vec4(dot(_e169, _e171)).y;
    let _e178 = r1_;
    let _e182 = c[2];
    r2_ = (_e178.yyyy * _e182);
    let _e187 = c[5];
    let _e189 = r0_;
    r1_.x = vec4(dot(_e187, _e189)).x;
    let _e197 = c[7];
    let _e199 = r0_;
    r1_.z = vec4(dot(_e197, _e199)).z;
    let _e206 = r1_;
    let _e210 = c[1];
    let _e212 = r2_;
    r0_ = ((_e206.xxxx * _e210) + _e212);
    let _e217 = r1_;
    o3_.x = _e217.x;
    o3_.y = _e217.y;
    o3_.z = _e217.z;
    let _e226 = r1_;
    let _e230 = c[3];
    let _e232 = r0_;
    r0_ = ((_e226.zzzz * _e230) + _e232);
    let _e237 = r0_;
    let _e240 = c[4];
    r0_ = (_e237 + _e240);
    let _e245 = c[8];
    let _e248 = r0_;
    let _e252 = r0_;
    o0_.x = ((_e245.xxxx * -(_e248.wwww)) + _e252.xxxx).x;
    let _e261 = c[8];
    let _e264 = r0_;
    let _e267 = r0_;
    o0_.y = ((_e261.yyyy * _e264.wwww) + _e267.yyyy).y;
    let _e275 = r0_;
    o0_.z = _e275.z;
    o0_.w = _e275.w;
    let _e282 = r0_;
    let _e283 = _e282.zwzw;
    o1_.x = _e283.x;
    o1_.y = _e283.y;
    let _e290 = v2_;
    o2_.w = _e290.wwww.w;
    o3_.w = vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzz.w;
    let _e305 = v1_;
    o4_.x = _e305.x;
    o4_.y = _e305.y;
    let _e312 = v3_;
    let _e313 = _e312.xyxy;
    o4_.z = _e313.z;
    o4_.w = _e313.w;
    let _e320 = o0_;
    let _e322 = o1_;
    let _e324 = o2_;
    let _e326 = o3_;
    let _e328 = o4_;
    return Output(_e320, _e322, _e324, _e326, _e328);
}
