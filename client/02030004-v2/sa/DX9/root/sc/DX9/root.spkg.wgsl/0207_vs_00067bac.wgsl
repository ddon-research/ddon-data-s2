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
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o3_: vec4<f32>;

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
    let _e167 = c[6];
    let _e169 = r0_;
    r1_.x = vec4(dot(_e167, _e169)).x;
    let _e176 = r1_;
    let _e180 = c[2];
    r1_ = (_e176.xxxx * _e180);
    let _e185 = c[5];
    let _e187 = r0_;
    r2_.x = vec4(dot(_e185, _e187)).x;
    let _e195 = c[7];
    let _e197 = r0_;
    r0_.x = vec4(dot(_e195, _e197)).x;
    let _e204 = r2_;
    let _e208 = c[1];
    let _e210 = r1_;
    r1_ = ((_e204.xxxx * _e208) + _e210);
    let _e215 = r0_;
    let _e219 = c[3];
    let _e221 = r1_;
    r0_ = ((_e215.xxxx * _e219) + _e221);
    let _e226 = r0_;
    let _e229 = c[4];
    r0_ = (_e226 + _e229);
    let _e234 = c[9];
    let _e237 = r0_;
    let _e241 = r0_;
    o0_.x = ((_e234.xxxx * -(_e237.wwww)) + _e241.xxxx).x;
    let _e250 = c[9];
    let _e253 = r0_;
    let _e256 = r0_;
    o0_.y = ((_e250.yyyy * _e253.wwww) + _e256.yyyy).y;
    let _e264 = r0_;
    let _e268 = c[8];
    o0_.z = (_e264.zzzz + _e268.zzzz).z;
    let _e275 = r0_;
    o0_.w = _e275.wwww.w;
    let _e281 = r0_;
    let _e282 = _e281.zwzw;
    o1_.x = _e282.x;
    o1_.y = _e282.y;
    let _e289 = v2_;
    o2_.w = _e289.wwww.w;
    let _e295 = v1_;
    o3_ = _e295.xyxy;
    let _e299 = o0_;
    let _e301 = o1_;
    let _e303 = o2_;
    let _e305 = o3_;
    return Output(_e299, _e301, _e303, _e305);
}
