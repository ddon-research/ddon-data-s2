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
    let _e159 = r0_;
    r0_.x = select(abs(_e159.yyyy), vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx, (_e150.xxxx >= vec4(0f))).x;
    let _e170 = r0_;
    r0_.x = ((_e170.xxxx * -(vec4<f32>(2f, 1f, -1f, -0f).xxxx)) + vec4<f32>(2f, 1f, -1f, -0f).yyyy).x;
    let _e191 = r1_;
    let _e194 = r0_;
    let _e198 = c[8];
    r0_.x = ((_e191.wwww * _e194.xxxx) + -(_e198.xxxx)).x;
    let _e208 = c[8];
    let _e213 = c[8];
    r0_.y = (-(_e208.xxxx) + _e213.yyyy).y;
    let _e220 = r0_;
    r0_.y = vec4((1f / _e220.yyyy.w)).y;
    let _e230 = r0_;
    let _e233 = r0_;
    r0_.x = saturate((_e230.yyyy * _e233.xxxx)).x;
    let _e241 = r0_;
    let _e246 = c[7];
    r0_.y = (-(_e241.xxxx) + _e246.xxxx).y;
    let _e253 = r0_;
    r2_ = select(vec4<f32>(2f, 1f, -1f, -0f).wwww, vec4<f32>(2f, 1f, -1f, -0f).zzzz, (_e253.yyyy >= vec4(0f)));
    let _e273 = r2_;
    if ((((_e273.x < 0f) || (_e273.y < 0f)) || (_e273.z < 0f)) || (_e273.w < 0f)) {
        discard;
    }
    let _e287 = r0_;
    let _e290 = r1_;
    let _e292 = (_e287.xxxx * _e290.xxyz);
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
