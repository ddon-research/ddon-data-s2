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
    r0_.x = (_e153.wwww * _e156.xxxx).x;
    let _e164 = c[8];
    let _e166 = r1_;
    r0_.y = vec4(dot(_e164.xyz, _e166.xyz)).y;
    let _e175 = r0_;
    let _e179 = c[9];
    r0_.y = (_e175.yyyy + -(_e179.xxxx)).y;
    let _e188 = c[9];
    let _e193 = c[9];
    r0_.z = (-(_e188.xxxx) + _e193.yyyy).z;
    let _e200 = r0_;
    r0_.z = vec4((1f / _e200.zzzz.w)).z;
    let _e210 = r0_;
    let _e213 = r0_;
    r0_.y = saturate((_e210.zzzz * _e213.yyyy)).y;
    let _e221 = r0_;
    let _e224 = r0_;
    r0_.z = (_e221.yyyy * _e224.xxxx).z;
    let _e231 = r0_;
    let _e234 = r0_;
    let _e239 = c[7];
    r0_.x = ((_e231.xxxx * -(_e234.yyyy)) + _e239.xxxx).x;
    let _e247 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e247.xxxx >= vec4(0f)));
    let _e267 = r2_;
    if ((((_e267.x < 0f) || (_e267.y < 0f)) || (_e267.z < 0f)) || (_e267.w < 0f)) {
        discard;
    }
    let _e281 = r1_;
    let _e285 = c[5];
    let _e287 = (_e281.xyzz * _e285.xxxx);
    r0_.x = _e287.x;
    r0_.y = _e287.y;
    r0_.w = _e287.w;
    let _e296 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e296.xxxx.w))).x;
    let _e306 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e306.yyyy.w))).y;
    let _e316 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e316.wwww.w))).w;
    let _e326 = r0_;
    oC0_.x = vec4((1f / _e326.xxxx.w)).x;
    let _e336 = r0_;
    oC0_.y = vec4((1f / _e336.yyyy.w)).y;
    let _e346 = r0_;
    oC0_.z = vec4((1f / _e346.wwww.w)).z;
    let _e356 = r0_;
    oC0_.w = _e356.zzzz.w;
    let _e362 = oC0_;
    return Output(_e362);
}
