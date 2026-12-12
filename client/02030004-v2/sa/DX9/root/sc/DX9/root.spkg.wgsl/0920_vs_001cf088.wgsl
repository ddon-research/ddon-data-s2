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
var<private> r2_: vec4<f32>;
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
    let _e167 = c[6];
    let _e169 = r0_;
    r1_.y = vec4(dot(_e167, _e169)).y;
    let _e176 = r1_;
    let _e180 = c[2];
    r2_ = (_e176.yyyy * _e180);
    let _e185 = c[5];
    let _e187 = r0_;
    r1_.x = vec4(dot(_e185, _e187)).x;
    let _e195 = c[7];
    let _e197 = r0_;
    r1_.z = vec4(dot(_e195, _e197)).z;
    let _e204 = r1_;
    let _e208 = c[1];
    let _e210 = r2_;
    r0_ = ((_e204.xxxx * _e208) + _e210);
    let _e215 = r1_;
    o3_.x = _e215.x;
    o3_.y = _e215.y;
    o3_.z = _e215.z;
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
    let _e288 = v2_;
    o2_.w = _e288.wwww.w;
    o3_.w = vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzz.w;
    let _e303 = v1_;
    o4_ = _e303.xyxy;
    let _e307 = o0_;
    let _e309 = o1_;
    let _e311 = o2_;
    let _e313 = o3_;
    let _e315 = o4_;
    return Output(_e307, _e309, _e311, _e313, _e315);
}
