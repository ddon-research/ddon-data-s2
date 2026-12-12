struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e27 = vPos;
    let _e28 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e27);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    let _e35 = r0_;
    let _e38 = c[6];
    let _e40 = (_e35 * _e38.zwzw);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    let _e47 = v5_;
    let _e52 = textureSample(t0_, s0_, _e47.xy);
    r1_ = _e52;
    let _e55 = r1_;
    let _e57 = r1_;
    let _e58 = (_e55 * _e57);
    r1_.x = _e58.x;
    r1_.y = _e58.y;
    r1_.z = _e58.z;
    let _e67 = r1_;
    let _e69 = v0_;
    r1_ = (_e67 * _e69);
    let _e73 = r0_;
    let _e78 = textureSample(t1_, s1_, _e73.xy);
    r0_ = _e78;
    let _e81 = r0_;
    r0_.x = vec4(dot(_e81.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e96 = r0_;
    let _e100 = c[3];
    r0_.x = (_e96.xxxx + _e100.zzzz).x;
    let _e107 = r0_;
    r0_.x = vec4((1f / _e107.xxxx.w)).x;
    let _e118 = c[4];
    let _e121 = r0_;
    let _e124 = v4_;
    r0_.x = ((_e118.zzzz * _e121.xxxx) + -(_e124.zzzz)).x;
    let _e133 = r0_;
    let _e137 = v3_;
    let _e147 = ((abs(_e133.xxxx) * _e137.wwww) + -(vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yxzw));
    r0_.x = _e147.x;
    r0_.y = _e147.y;
    let _e154 = r0_;
    let _e163 = r0_;
    r0_.x = select(abs(_e163.yyyy), vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx, (_e154.xxxx >= vec4(0f))).x;
    let _e174 = r0_;
    r0_.x = ((_e174.xxxx * -(vec4<f32>(2f, 1f, -1f, -0f).xxxx)) + vec4<f32>(2f, 1f, -1f, -0f).yyyy).x;
    let _e195 = r1_;
    let _e198 = r0_;
    let _e202 = c[8];
    r0_.x = ((_e195.wwww * _e198.xxxx) + -(_e202.xxxx)).x;
    let _e212 = c[8];
    let _e217 = c[8];
    r0_.y = (-(_e212.xxxx) + _e217.yyyy).y;
    let _e224 = r0_;
    r0_.y = vec4((1f / _e224.yyyy.w)).y;
    let _e234 = r0_;
    let _e237 = r0_;
    r0_.x = saturate((_e234.yyyy * _e237.xxxx)).x;
    let _e245 = r0_;
    let _e250 = c[7];
    r0_.y = (-(_e245.xxxx) + _e250.xxxx).y;
    let _e257 = r0_;
    r2_ = select(vec4<f32>(2f, 1f, -1f, -0f).wwww, vec4<f32>(2f, 1f, -1f, -0f).zzzz, (_e257.yyyy >= vec4(0f)));
    let _e277 = r2_;
    if ((((_e277.x < 0f) || (_e277.y < 0f)) || (_e277.z < 0f)) || (_e277.w < 0f)) {
        discard;
    }
    let _e291 = v2_;
    let _e299 = min(_e291.xxyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.y = _e299.y;
    r0_.z = _e299.z;
    r0_.w = _e299.w;
    let _e308 = r1_;
    let _e311 = r0_;
    let _e313 = v1_;
    let _e316 = ((_e308.xxyz * _e311) + _e313.xxyz);
    r0_.y = _e316.y;
    r0_.z = _e316.z;
    r0_.w = _e316.w;
    let _e325 = r0_;
    let _e328 = c[5];
    let _e330 = (_e325 * _e328.xxxx);
    r0_.y = _e330.y;
    r0_.z = _e330.z;
    r0_.w = _e330.w;
    let _e339 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e339.yyyy.w))).y;
    let _e349 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e349.zzzz.w))).z;
    let _e359 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e359.wwww.w))).w;
    let _e369 = r0_;
    oC0_.x = vec4((1f / _e369.yyyy.w)).x;
    let _e379 = r0_;
    oC0_.y = vec4((1f / _e379.zzzz.w)).y;
    let _e389 = r0_;
    oC0_.z = vec4((1f / _e389.wwww.w)).z;
    let _e399 = r0_;
    oC0_.w = _e399.xxxx.w;
    let _e405 = oC0_;
    return Output(_e405);
}
