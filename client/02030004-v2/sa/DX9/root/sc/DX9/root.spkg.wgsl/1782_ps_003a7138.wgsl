struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e21 = vPos;
    let _e22 = (vec4<f32>(0.5f, 2f, -1.5f, 0f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = v2_;
    let _e34 = textureSample(t0_, s0_, _e29.xy);
    r1_ = _e34;
    let _e37 = r1_;
    let _e52 = ((_e37.xyxy * vec4<f32>(0.5f, 2f, -1.5f, 0f).yyyy) + vec4<f32>(0.5f, 2f, -1.5f, 0f).zzzz);
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e59 = r0_;
    let _e61 = v1_;
    let _e63 = (_e59 * _e61.wwww);
    r0_.z = _e63.z;
    r0_.w = _e63.w;
    let _e70 = r0_;
    let _e73 = c[1];
    let _e76 = r0_;
    let _e79 = ((_e70 * _e73.zwzw) + _e76.zwzw);
    r0_.x = _e79.x;
    r0_.y = _e79.y;
    let _e86 = r0_;
    let _e89 = c[3];
    let _e90 = max(_e86, _e89);
    r2_.x = _e90.x;
    r2_.y = _e90.y;
    let _e98 = c[3];
    let _e101 = r2_;
    let _e102 = min(_e98.zwzw, _e101);
    r0_.x = _e102.x;
    r0_.y = _e102.y;
    let _e109 = r0_;
    let _e114 = textureSample(t1_, s1_, _e109.xy);
    r0_ = _e114;
    let _e117 = r0_;
    let _e119 = r0_;
    let _e120 = (_e117 * _e119);
    r1_.x = _e120.x;
    r1_.y = _e120.y;
    r1_.z = _e120.z;
    let _e129 = r1_;
    let _e131 = v0_;
    r0_ = (_e129 * _e131);
    let _e135 = v0_;
    let _e138 = r1_;
    let _e143 = c[2];
    r1_.x = ((_e135.wwww * -(_e138.wwww)) + _e143.xxxx).x;
    let _e151 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e151.xxxx >= vec4(0f)));
    let _e171 = r1_;
    if ((((_e171.x < 0f) || (_e171.y < 0f)) || (_e171.z < 0f)) || (_e171.w < 0f)) {
        discard;
    }
    let _e185 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e185.xxxx.w))).x;
    let _e195 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e195.yyyy.w))).y;
    let _e205 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e205.zzzz.w))).z;
    let _e215 = r0_;
    oC0_.x = vec4((1f / _e215.xxxx.w)).x;
    let _e225 = r0_;
    oC0_.y = vec4((1f / _e225.yyyy.w)).y;
    let _e235 = r0_;
    oC0_.z = vec4((1f / _e235.zzzz.w)).z;
    let _e245 = r0_;
    oC0_.w = _e245.wwww.w;
    let _e251 = oC0_;
    return Output(_e251);
}
