struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r3_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e9 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r0_.z = _e9.z;
    r0_.w = _e9.w;
    let _e16 = v1_;
    let _e20 = c[6];
    let _e24 = c[6];
    r1_.x = ((_e16.xxxx * _e20.xxxx) + _e24.yyyy).x;
    let _e35 = vec4<f32>(1f, 0f, 2f, 0f);
    r2_.x = _e35.x;
    r2_.y = _e35.y;
    r2_.z = _e35.z;
    let _e44 = r2_;
    let _e48 = c[6];
    let _e50 = (_e44.xxyy * _e48.zzzz);
    r1_.y = _e50.y;
    r1_.z = _e50.z;
    r1_.w = _e50.w;
    let _e60 = c[7];
    let _e62 = r2_;
    let _e64 = r1_;
    let _e66 = ((_e60 * _e62) + _e64);
    r0_.x = _e66.x;
    r0_.y = _e66.y;
    let _e73 = r0_;
    let _e78 = textureSampleLevel(t0_, s0_, _e73.xy, _e73.w);
    r0_ = _e78;
    let _e81 = v0_;
    r3_ = ((_e81.xyzx * vec4<f32>(1f, 0f, 2f, 0f).xxxy) + vec4<f32>(1f, 0f, 2f, 0f).yyyx);
    let _e99 = r0_;
    let _e101 = r3_;
    r0_.y = vec4(dot(_e99, _e101)).y;
    let _e109 = c[7];
    let _e111 = r2_;
    let _e114 = r1_;
    let _e116 = ((_e109 * _e111.zyzw) + _e114);
    r2_.x = _e116.x;
    r2_.y = _e116.y;
    let _e123 = r1_;
    let _e128 = textureSampleLevel(t0_, s0_, _e123.xy, _e123.w);
    r1_ = _e128;
    let _e131 = r1_;
    let _e133 = r3_;
    r0_.x = vec4(dot(_e131, _e133)).x;
    let _e144 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r2_.z = _e144.z;
    r2_.w = _e144.w;
    let _e151 = r2_;
    let _e156 = textureSampleLevel(t0_, s0_, _e151.xy, _e151.w);
    r1_ = _e156;
    let _e159 = r1_;
    let _e161 = r3_;
    r0_.z = vec4(dot(_e159, _e161)).z;
    let _e169 = c[8];
    r1_.y = _e169.y;
    r1_.z = _e169.z;
    r1_.w = _e169.w;
    let _e178 = r1_;
    let _e182 = c[9];
    let _e185 = r0_;
    let _e187 = ((_e178.yzww * _e182.xxxx) + _e185);
    r0_.x = _e187.x;
    r0_.y = _e187.y;
    r0_.z = _e187.z;
    let _e196 = r0_;
    let _e200 = c[2];
    r1_ = (_e196.yyyy * _e200);
    let _e204 = r0_;
    let _e208 = c[1];
    let _e210 = r1_;
    r1_ = ((_e204.xxxx * _e208) + _e210);
    let _e215 = r0_;
    let _e219 = c[3];
    let _e221 = r1_;
    r1_ = ((_e215.zzzz * _e219) + _e221);
    let _e226 = r0_;
    o2_.x = _e226.x;
    o2_.y = _e226.y;
    o2_.z = _e226.z;
    let _e235 = r1_;
    let _e238 = c[4];
    r0_ = (_e235 + _e238);
    let _e243 = c[5];
    let _e246 = r0_;
    let _e250 = r0_;
    o0_.x = ((_e243.xxxx * -(_e246.wwww)) + _e250.xxxx).x;
    let _e259 = c[5];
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
    o2_.w = vec4<f32>(1f, 0f, 2f, 0f).yyyy.w;
    let _e297 = o0_;
    let _e299 = o1_;
    let _e301 = o2_;
    return Output(_e297, _e299, _e301);
}
