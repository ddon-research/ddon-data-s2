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
    let _e191 = r0_;
    let _e194 = r1_;
    r0_.y = (_e191.xxxx * _e194.wwww).y;
    let _e201 = r1_;
    let _e204 = r0_;
    let _e209 = c[7];
    r0_.x = ((_e201.wwww * -(_e204.xxxx)) + _e209.xxxx).x;
    let _e217 = r0_;
    r2_ = select(vec4<f32>(2f, 1f, -1f, -0f).wwww, vec4<f32>(2f, 1f, -1f, -0f).zzzz, (_e217.xxxx >= vec4(0f)));
    let _e237 = r2_;
    if ((((_e237.x < 0f) || (_e237.y < 0f)) || (_e237.z < 0f)) || (_e237.w < 0f)) {
        discard;
    }
    let _e251 = r0_;
    let _e254 = r1_;
    let _e256 = (_e251.yyyy * _e254.xyyz);
    r0_.x = _e256.x;
    r0_.z = _e256.z;
    r0_.w = _e256.w;
    let _e265 = r0_;
    let _e268 = c[5];
    let _e270 = (_e265 * _e268.xxxx);
    r0_.x = _e270.x;
    r0_.z = _e270.z;
    r0_.w = _e270.w;
    let _e279 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e279.xxxx.w))).x;
    let _e289 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e289.zzzz.w))).z;
    let _e299 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e299.wwww.w))).w;
    let _e309 = r0_;
    oC0_.x = vec4((1f / _e309.xxxx.w)).x;
    let _e319 = r0_;
    oC0_.y = vec4((1f / _e319.zzzz.w)).y;
    let _e329 = r0_;
    oC0_.z = vec4((1f / _e329.wwww.w)).z;
    let _e339 = r0_;
    oC0_.w = _e339.yyyy.w;
    let _e345 = oC0_;
    return Output(_e345);
}
