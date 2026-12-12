struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e25 = vPos;
    let _e26 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e25);
    r0_.x = _e26.x;
    r0_.y = _e26.y;
    let _e33 = r0_;
    let _e36 = c[6];
    let _e38 = (_e33 * _e36.zwzw);
    r0_.x = _e38.x;
    r0_.y = _e38.y;
    let _e45 = r0_;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r0_ = _e50;
    let _e53 = r0_;
    r0_.x = vec4(dot(_e53.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e68 = r0_;
    let _e72 = c[3];
    r0_.x = (_e68.xxxx + _e72.zzzz).x;
    let _e79 = r0_;
    r0_.x = vec4((1f / _e79.xxxx.w)).x;
    let _e90 = c[4];
    let _e93 = r0_;
    let _e96 = v4_;
    r0_.x = ((_e90.zzzz * _e93.xxxx) + -(_e96.zzzz)).x;
    let _e105 = r0_;
    let _e109 = v3_;
    let _e119 = ((abs(_e105.xxxx) * _e109.wwww) + -(vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yxzw));
    r0_.x = _e119.x;
    r0_.y = _e119.y;
    let _e126 = r0_;
    let _e135 = r0_;
    r0_.x = select(abs(_e135.yyyy), vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx, (_e126.xxxx >= vec4(0f))).x;
    let _e146 = r0_;
    r0_.x = ((_e146.xxxx * -(vec4<f32>(2f, 1f, -1f, -0f).xxxx)) + vec4<f32>(2f, 1f, -1f, -0f).yyyy).x;
    let _e167 = r0_;
    let _e170 = v0_;
    r0_.y = (_e167.xxxx * _e170.wwww).y;
    let _e177 = v0_;
    let _e180 = r0_;
    let _e185 = c[7];
    r0_.x = ((_e177.wwww * -(_e180.xxxx)) + _e185.xxxx).x;
    let _e193 = r0_;
    r1_ = select(vec4<f32>(2f, 1f, -1f, -0f).wwww, vec4<f32>(2f, 1f, -1f, -0f).zzzz, (_e193.xxxx >= vec4(0f)));
    let _e213 = r1_;
    if ((((_e213.x < 0f) || (_e213.y < 0f)) || (_e213.z < 0f)) || (_e213.w < 0f)) {
        discard;
    }
    let _e227 = v2_;
    let _e235 = min(_e227.xyyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.x = _e235.x;
    r0_.z = _e235.z;
    r0_.w = _e235.w;
    let _e244 = v0_;
    r1_.x = _e244.x;
    r1_.y = _e244.y;
    r1_.z = _e244.z;
    let _e253 = r1_;
    let _e256 = r0_;
    let _e258 = v1_;
    let _e261 = ((_e253.xyyz * _e256) + _e258.xyyz);
    r0_.x = _e261.x;
    r0_.z = _e261.z;
    r0_.w = _e261.w;
    let _e270 = r0_;
    let _e273 = c[5];
    let _e275 = (_e270 * _e273.xxxx);
    r0_.x = _e275.x;
    r0_.z = _e275.z;
    r0_.w = _e275.w;
    let _e284 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e284.xxxx.w))).x;
    let _e294 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e294.zzzz.w))).z;
    let _e304 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e304.wwww.w))).w;
    let _e314 = r0_;
    oC0_.x = vec4((1f / _e314.xxxx.w)).x;
    let _e324 = r0_;
    oC0_.y = vec4((1f / _e324.zzzz.w)).y;
    let _e334 = r0_;
    oC0_.z = vec4((1f / _e334.wwww.w)).z;
    let _e344 = r0_;
    oC0_.w = _e344.yyyy.w;
    let _e350 = oC0_;
    return Output(_e350);
}
