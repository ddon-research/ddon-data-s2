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
    r0_.x = (abs(_e129.xxxx) * _e133.wwww).x;
    let _e140 = r0_;
    r2_.x = min(_e140.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e153 = r1_;
    let _e156 = r2_;
    let _e160 = c[8];
    r0_.x = ((_e153.wwww * _e156.xxxx) + -(_e160.xxxx)).x;
    let _e170 = c[8];
    let _e175 = c[8];
    r0_.y = (-(_e170.xxxx) + _e175.yyyy).y;
    let _e182 = r0_;
    r0_.y = vec4((1f / _e182.yyyy.w)).y;
    let _e192 = r0_;
    let _e195 = r0_;
    r0_.x = saturate((_e192.yyyy * _e195.xxxx)).x;
    let _e203 = r0_;
    let _e207 = c[8];
    r0_.x = (_e203.xxxx * _e207.zzzz).x;
    let _e214 = r0_;
    r0_.x = (_e214.xxxx * vec4<f32>(-5.77078f, -1f, -0f, 0f).xxxx).x;
    let _e227 = r0_;
    r0_.x = vec4(exp2(_e227.xxxx.w)).x;
    let _e236 = r0_;
    r0_.x = (-(_e236.xxxx) + vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e250 = r0_;
    let _e255 = c[7];
    r0_.y = (-(_e250.xxxx) + _e255.xxxx).y;
    let _e262 = r0_;
    r2_ = select(vec4<f32>(-5.77078f, -1f, -0f, 0f).zzzz, vec4<f32>(-5.77078f, -1f, -0f, 0f).yyyy, (_e262.yyyy >= vec4(0f)));
    let _e282 = r2_;
    if ((((_e282.x < 0f) || (_e282.y < 0f)) || (_e282.z < 0f)) || (_e282.w < 0f)) {
        discard;
    }
    let _e296 = r0_;
    let _e299 = r1_;
    let _e301 = (_e296.xxxx * _e299.xxyz);
    r0_.y = _e301.y;
    r0_.z = _e301.z;
    r0_.w = _e301.w;
    let _e310 = r0_;
    let _e313 = c[5];
    let _e315 = (_e310 * _e313.xxxx);
    r0_.y = _e315.y;
    r0_.z = _e315.z;
    r0_.w = _e315.w;
    let _e324 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e324.yyyy.w))).y;
    let _e334 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e334.zzzz.w))).z;
    let _e344 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e344.wwww.w))).w;
    let _e354 = r0_;
    oC0_.x = vec4((1f / _e354.yyyy.w)).x;
    let _e364 = r0_;
    oC0_.y = vec4((1f / _e364.zzzz.w)).y;
    let _e374 = r0_;
    oC0_.z = vec4((1f / _e374.wwww.w)).z;
    let _e384 = r0_;
    oC0_.w = _e384.xxxx.w;
    let _e390 = oC0_;
    return Output(_e390);
}
