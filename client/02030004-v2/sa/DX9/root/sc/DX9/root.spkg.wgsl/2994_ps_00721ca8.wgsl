struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e23 = vPos;
    let _e24 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e23);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    let _e31 = r0_;
    let _e34 = c[6];
    let _e36 = (_e31 * _e34.zwzw);
    r0_.x = _e36.x;
    r0_.y = _e36.y;
    let _e43 = v3_;
    let _e48 = textureSample(t0_, s0_, _e43.xy);
    r1_ = _e48;
    let _e51 = r1_;
    let _e53 = r1_;
    let _e54 = (_e51 * _e53);
    r1_.x = _e54.x;
    r1_.y = _e54.y;
    r1_.z = _e54.z;
    let _e63 = r1_;
    let _e65 = v0_;
    r1_ = (_e63 * _e65);
    let _e69 = r0_;
    let _e74 = textureSample(t1_, s1_, _e69.xy);
    r0_ = _e74;
    let _e77 = r0_;
    r0_.x = vec4(dot(_e77.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e92 = r0_;
    let _e96 = c[3];
    r0_.x = (_e92.xxxx + _e96.zzzz).x;
    let _e103 = r0_;
    r0_.x = vec4((1f / _e103.xxxx.w)).x;
    let _e114 = c[4];
    let _e117 = r0_;
    let _e120 = v2_;
    r0_.x = ((_e114.zzzz * _e117.xxxx) + -(_e120.zzzz)).x;
    let _e129 = r0_;
    let _e133 = v1_;
    let _e143 = ((abs(_e129.xxxx) * _e133.wwww) + -(vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yxzw));
    r0_.x = _e143.x;
    r0_.y = _e143.y;
    let _e150 = r0_;
    r0_.y = ((abs(_e150.yyyy) * -(vec4<f32>(2f, 1f, 0f, -5.77078f).xxxx)) + vec4<f32>(2f, 1f, 0f, -5.77078f).yyyy).y;
    let _e172 = r0_;
    let _e175 = r1_;
    r0_.y = (_e172.yyyy * _e175.wwww).y;
    let _e182 = r0_;
    let _e191 = r0_;
    r0_.x = select(_e191.yyyy, vec4<f32>(2f, 1f, 0f, -5.77078f).zzzz, (_e182.xxxx >= vec4(0f))).x;
    let _e201 = r0_;
    let _e205 = c[8];
    r0_.x = (_e201.xxxx + -(_e205.xxxx)).x;
    let _e214 = c[8];
    let _e219 = c[8];
    r0_.y = (-(_e214.xxxx) + _e219.yyyy).y;
    let _e226 = r0_;
    r0_.y = vec4((1f / _e226.yyyy.w)).y;
    let _e236 = r0_;
    let _e239 = r0_;
    r0_.x = saturate((_e236.yyyy * _e239.xxxx)).x;
    let _e247 = r0_;
    let _e251 = c[8];
    r0_.x = (_e247.xxxx * _e251.zzzz).x;
    let _e258 = r0_;
    r0_.x = (_e258.xxxx * vec4<f32>(2f, 1f, 0f, -5.77078f).wwww).x;
    let _e271 = r0_;
    r0_.x = vec4(exp2(_e271.xxxx.w)).x;
    let _e280 = r0_;
    r0_.x = (-(_e280.xxxx) + vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e294 = r0_;
    let _e299 = c[7];
    r0_.y = (-(_e294.xxxx) + _e299.xxxx).y;
    let _e306 = r0_;
    r2_ = select(-(vec4<f32>(2f, 1f, 0f, -5.77078f).zzzz), -(vec4<f32>(2f, 1f, 0f, -5.77078f).yyyy), (_e306.yyyy >= vec4(0f)));
    let _e328 = r2_;
    if ((((_e328.x < 0f) || (_e328.y < 0f)) || (_e328.z < 0f)) || (_e328.w < 0f)) {
        discard;
    }
    let _e342 = r1_;
    let _e346 = c[5];
    let _e348 = (_e342.xxyz * _e346.xxxx);
    r0_.y = _e348.y;
    r0_.z = _e348.z;
    r0_.w = _e348.w;
    let _e357 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e357.yyyy.w))).y;
    let _e367 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e367.zzzz.w))).z;
    let _e377 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e377.wwww.w))).w;
    let _e387 = r0_;
    oC0_.x = vec4((1f / _e387.yyyy.w)).x;
    let _e397 = r0_;
    oC0_.y = vec4((1f / _e397.zzzz.w)).y;
    let _e407 = r0_;
    oC0_.z = vec4((1f / _e407.wwww.w)).z;
    let _e417 = r0_;
    oC0_.w = _e417.xxxx.w;
    let _e423 = oC0_;
    return Output(_e423);
}
