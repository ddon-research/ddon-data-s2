struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @location(5) in_v4_: vec4<f32>, @location(6) in_v5_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    let _e14 = c[6];
    let _e18 = v0_;
    r0_.x = (-(_e14.zzzz) + _e18.yyyy).x;
    let _e25 = r0_;
    let _e29 = c[6];
    r0_.x = saturate((_e25.xxxx * _e29.wwww)).x;
    let _e37 = r0_;
    let _e41 = c[5];
    r0_.x = (_e37.xxxx * _e41.wwww).x;
    let _e49 = c[6];
    let _e53 = v3_;
    r0_.y = (-(_e49.xxxx) + _e53.yyyy).y;
    let _e60 = r0_;
    let _e64 = c[6];
    r0_.y = saturate((_e60.yyyy * _e64.yyyy)).y;
    let _e72 = r0_;
    let _e76 = c[7];
    r0_.y = (_e72.yyyy * _e76.wwww).y;
    let _e83 = r0_;
    let _e86 = c[8];
    let _e88 = (_e83 * _e86.yzzw);
    r0_.x = _e88.x;
    r0_.y = _e88.y;
    let _e95 = r0_;
    let _e98 = r0_;
    r1_.x = max(_e95.xxxx, _e98.yyyy).x;
    let _e105 = v5_;
    let _e106 = _e105.zwzw;
    let _e111 = textureSample(t1_, s1_, _e106.xy);
    r0_ = _e111;
    let _e114 = v4_;
    let _e119 = textureSample(t0_, s0_, _e114.xy);
    r2_ = _e119;
    let _e122 = r2_;
    let _e125 = v1_;
    r0_.x = (_e122.wwww * _e125.wwww).x;
    let _e132 = r2_;
    let _e135 = r2_;
    let _e137 = (_e132.xxyz * _e135.xxyz);
    r1_.y = _e137.y;
    r1_.z = _e137.z;
    r1_.w = _e137.w;
    let _e146 = r1_;
    let _e149 = c[4];
    let _e150 = (_e146 * _e149);
    r1_.y = _e150.y;
    r1_.z = _e150.z;
    r1_.w = _e150.w;
    let _e159 = r0_;
    let _e162 = r0_;
    r0_.x = (_e159.yyyy * _e162.xxxx).x;
    let _e169 = r0_;
    let _e173 = c[3];
    r0_.x = (_e169.xxxx * _e173.wwww).x;
    let _e180 = r0_;
    let _e184 = c[2];
    r0_.x = (_e180.xxxx * _e184.xxxx).x;
    let _e191 = r1_;
    let _e194 = r0_;
    let _e198 = r0_;
    oC0_.w = ((_e191.xxxx * -(_e194.xxxx)) + _e198.xxxx).w;
    let _e207 = c[3];
    let _e209 = v1_;
    let _e210 = (_e207 * _e209);
    r0_.x = _e210.x;
    r0_.y = _e210.y;
    r0_.z = _e210.z;
    let _e219 = r0_;
    let _e221 = v2_;
    let _e223 = (_e219 * _e221.wwww);
    r0_.x = _e223.x;
    r0_.y = _e223.y;
    r0_.z = _e223.z;
    let _e232 = r0_;
    let _e234 = r1_;
    let _e236 = (_e232 * _e234.yzww);
    r0_.x = _e236.x;
    r0_.y = _e236.y;
    r0_.z = _e236.z;
    let _e245 = r0_;
    let _e248 = c[1];
    let _e250 = (_e245 * _e248.xxxx);
    r0_.x = _e250.x;
    r0_.y = _e250.y;
    r0_.z = _e250.z;
    let _e259 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e259.xxxx.w))).x;
    let _e269 = r0_;
    oC0_.x = vec4((1f / _e269.xxxx.w)).x;
    let _e279 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e279.yyyy.w))).x;
    let _e289 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e289.zzzz.w))).y;
    let _e299 = r0_;
    oC0_.z = vec4((1f / _e299.yyyy.w)).z;
    let _e309 = r0_;
    oC0_.y = vec4((1f / _e309.xxxx.w)).y;
    let _e319 = oC0_;
    return Output(_e319);
}
