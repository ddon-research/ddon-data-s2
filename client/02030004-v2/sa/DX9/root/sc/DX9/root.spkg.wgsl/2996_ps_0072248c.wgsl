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
    r0_.x = (abs(_e133.xxxx) * _e137.wwww).x;
    let _e144 = r0_;
    r2_.x = min(_e144.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e157 = r1_;
    let _e160 = r2_;
    let _e164 = c[8];
    r0_.x = ((_e157.wwww * _e160.xxxx) + -(_e164.xxxx)).x;
    let _e174 = c[8];
    let _e179 = c[8];
    r0_.y = (-(_e174.xxxx) + _e179.yyyy).y;
    let _e186 = r0_;
    r0_.y = vec4((1f / _e186.yyyy.w)).y;
    let _e196 = r0_;
    let _e199 = r0_;
    r0_.x = saturate((_e196.yyyy * _e199.xxxx)).x;
    let _e207 = r0_;
    let _e212 = c[7];
    r0_.y = (-(_e207.xxxx) + _e212.xxxx).y;
    let _e219 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e219.yyyy >= vec4(0f)));
    let _e239 = r2_;
    if ((((_e239.x < 0f) || (_e239.y < 0f)) || (_e239.z < 0f)) || (_e239.w < 0f)) {
        discard;
    }
    let _e253 = r1_;
    let _e257 = c[5];
    let _e259 = (_e253.xxyz * _e257.wwww);
    r0_.y = _e259.y;
    r0_.z = _e259.z;
    r0_.w = _e259.w;
    let _e268 = v2_;
    let _e275 = min(_e268, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r1_.x = _e275.x;
    r1_.y = _e275.y;
    r1_.z = _e275.z;
    let _e284 = r0_;
    let _e286 = r1_;
    let _e289 = v1_;
    let _e292 = ((_e284 * _e286.xxyz) + _e289.xxyz);
    r0_.y = _e292.y;
    r0_.z = _e292.z;
    r0_.w = _e292.w;
    let _e301 = r0_;
    let _e304 = c[5];
    let _e306 = (_e301 * _e304.xxxx);
    r0_.y = _e306.y;
    r0_.z = _e306.z;
    r0_.w = _e306.w;
    let _e315 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e315.yyyy.w))).y;
    let _e325 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e325.zzzz.w))).z;
    let _e335 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e335.wwww.w))).w;
    let _e345 = r0_;
    oC0_.x = vec4((1f / _e345.yyyy.w)).x;
    let _e355 = r0_;
    oC0_.y = vec4((1f / _e355.zzzz.w)).y;
    let _e365 = r0_;
    oC0_.z = vec4((1f / _e365.wwww.w)).z;
    let _e375 = r0_;
    oC0_.w = _e375.xxxx.w;
    let _e381 = oC0_;
    return Output(_e381);
}
