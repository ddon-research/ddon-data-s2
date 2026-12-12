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
    r0_.y = ((abs(_e154.yyyy) * -(vec4<f32>(2f, 1f, 0f, -5.77078f).xxxx)) + vec4<f32>(2f, 1f, 0f, -5.77078f).yyyy).y;
    let _e176 = r0_;
    let _e179 = r1_;
    r0_.y = (_e176.yyyy * _e179.wwww).y;
    let _e186 = r0_;
    let _e195 = r0_;
    r0_.x = select(_e195.yyyy, vec4<f32>(2f, 1f, 0f, -5.77078f).zzzz, (_e186.xxxx >= vec4(0f))).x;
    let _e205 = r0_;
    let _e209 = c[8];
    r0_.x = (_e205.xxxx + -(_e209.xxxx)).x;
    let _e218 = c[8];
    let _e223 = c[8];
    r0_.y = (-(_e218.xxxx) + _e223.yyyy).y;
    let _e230 = r0_;
    r0_.y = vec4((1f / _e230.yyyy.w)).y;
    let _e240 = r0_;
    let _e243 = r0_;
    r0_.x = saturate((_e240.yyyy * _e243.xxxx)).x;
    let _e251 = r0_;
    let _e255 = c[8];
    r0_.x = (_e251.xxxx * _e255.zzzz).x;
    let _e262 = r0_;
    r0_.x = (_e262.xxxx * vec4<f32>(2f, 1f, 0f, -5.77078f).wwww).x;
    let _e275 = r0_;
    r0_.x = vec4(exp2(_e275.xxxx.w)).x;
    let _e284 = r0_;
    r0_.x = (-(_e284.xxxx) + vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e298 = r0_;
    let _e303 = c[7];
    r0_.y = (-(_e298.xxxx) + _e303.xxxx).y;
    let _e310 = r0_;
    r2_ = select(-(vec4<f32>(2f, 1f, 0f, -5.77078f).zzzz), -(vec4<f32>(2f, 1f, 0f, -5.77078f).yyyy), (_e310.yyyy >= vec4(0f)));
    let _e332 = r2_;
    if ((((_e332.x < 0f) || (_e332.y < 0f)) || (_e332.z < 0f)) || (_e332.w < 0f)) {
        discard;
    }
    let _e346 = v2_;
    let _e354 = min(_e346.xxyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.y = _e354.y;
    r0_.z = _e354.z;
    r0_.w = _e354.w;
    let _e363 = r1_;
    let _e366 = r0_;
    let _e368 = v1_;
    let _e371 = ((_e363.xxyz * _e366) + _e368.xxyz);
    r0_.y = _e371.y;
    r0_.z = _e371.z;
    r0_.w = _e371.w;
    let _e380 = r0_;
    let _e383 = c[5];
    let _e385 = (_e380 * _e383.xxxx);
    r0_.y = _e385.y;
    r0_.z = _e385.z;
    r0_.w = _e385.w;
    let _e394 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e394.yyyy.w))).y;
    let _e404 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e404.zzzz.w))).z;
    let _e414 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e414.wwww.w))).w;
    let _e424 = r0_;
    oC0_.x = vec4((1f / _e424.yyyy.w)).x;
    let _e434 = r0_;
    oC0_.y = vec4((1f / _e434.zzzz.w)).y;
    let _e444 = r0_;
    oC0_.z = vec4((1f / _e444.wwww.w)).z;
    let _e454 = r0_;
    oC0_.w = _e454.xxxx.w;
    let _e460 = oC0_;
    return Output(_e460);
}
