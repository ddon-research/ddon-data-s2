struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> v6_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @location(8) in_v6_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    v6_ = in_v6_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e29 = vPos;
    let _e30 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e29);
    r0_.x = _e30.x;
    r0_.y = _e30.y;
    let _e37 = r0_;
    let _e40 = c[6];
    let _e42 = (_e37 * _e40.zwzw);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    let _e49 = v6_;
    let _e54 = textureSample(t0_, s0_, _e49.xy);
    r1_ = _e54;
    let _e57 = r1_;
    let _e59 = r1_;
    let _e60 = (_e57 * _e59);
    r1_.x = _e60.x;
    r1_.y = _e60.y;
    r1_.z = _e60.z;
    let _e69 = r1_;
    let _e71 = v0_;
    r1_ = (_e69 * _e71);
    let _e75 = r0_;
    let _e80 = textureSample(t1_, s1_, _e75.xy);
    r0_ = _e80;
    let _e83 = r0_;
    r0_.x = vec4(dot(_e83.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e98 = r0_;
    let _e102 = c[3];
    r0_.x = (_e98.xxxx + _e102.zzzz).x;
    let _e109 = r0_;
    r0_.x = vec4((1f / _e109.xxxx.w)).x;
    let _e120 = c[4];
    let _e123 = r0_;
    let _e126 = v5_;
    r0_.x = ((_e120.zzzz * _e123.xxxx) + -(_e126.zzzz)).x;
    let _e135 = r0_;
    let _e139 = v3_;
    r0_.x = (abs(_e135.xxxx) * _e139.wwww).x;
    let _e146 = r0_;
    r2_.x = min(_e146.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e159 = r1_;
    let _e162 = r2_;
    r0_.x = (_e159.wwww * _e162.xxxx).x;
    let _e169 = r1_;
    let _e172 = r2_;
    let _e177 = c[7];
    r0_.y = ((_e169.wwww * -(_e172.xxxx)) + _e177.xxxx).y;
    let _e185 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, -1.442695f, 0f).yyyy, vec4<f32>(-1f, -0f, -1.442695f, 0f).xxxx, (_e185.yyyy >= vec4(0f)));
    let _e205 = r2_;
    if ((((_e205.x < 0f) || (_e205.y < 0f)) || (_e205.z < 0f)) || (_e205.w < 0f)) {
        discard;
    }
    let _e220 = c[8];
    let _e223 = v4_;
    let _e226 = (_e220.xxyz + -(_e223.xxyz));
    r0_.y = _e226.y;
    r0_.z = _e226.z;
    r0_.w = _e226.w;
    let _e235 = r0_;
    let _e238 = r0_;
    r0_.y = vec4(dot(_e235.yzww.xyz, _e238.yzww.xyz)).y;
    let _e248 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e248.yyyy.w))).y;
    let _e258 = r0_;
    r0_.y = vec4((1f / _e258.yyyy.w)).y;
    let _e268 = r0_;
    let _e272 = c[8];
    r0_.y = (_e268.yyyy + -(_e272.wwww)).y;
    let _e280 = r0_;
    let _e284 = c[9];
    r0_.z = (_e280.yyyy * _e284.wwww).z;
    let _e291 = r0_;
    r0_.z = (_e291.zzzz * vec4<f32>(-1f, -0f, -1.442695f, 0f).zzzz).z;
    let _e304 = r0_;
    r0_.z = vec4(exp2(_e304.zzzz.w)).z;
    let _e313 = r0_;
    let _e316 = r0_;
    r0_.y = select(vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy, _e316.zzzz, (_e313.yyyy >= vec4(0f))).y;
    let _e332 = r0_;
    let _e335 = r1_;
    let _e338 = c[9];
    let _e339 = mix(_e338, _e335, _e332.yyyy);
    r2_.x = _e339.x;
    r2_.y = _e339.y;
    r2_.z = _e339.z;
    let _e348 = v2_;
    let _e356 = min(_e348.xxyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.y = _e356.y;
    r0_.z = _e356.z;
    r0_.w = _e356.w;
    let _e365 = r2_;
    let _e368 = r0_;
    let _e370 = v1_;
    let _e373 = ((_e365.xxyz * _e368) + _e370.xxyz);
    r0_.y = _e373.y;
    r0_.z = _e373.z;
    r0_.w = _e373.w;
    let _e382 = r0_;
    let _e385 = c[5];
    let _e387 = (_e382 * _e385.xxxx);
    r0_.y = _e387.y;
    r0_.z = _e387.z;
    r0_.w = _e387.w;
    let _e396 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e396.yyyy.w))).y;
    let _e406 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e406.zzzz.w))).z;
    let _e416 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e416.wwww.w))).w;
    let _e426 = r0_;
    oC0_.x = vec4((1f / _e426.yyyy.w)).x;
    let _e436 = r0_;
    oC0_.y = vec4((1f / _e436.zzzz.w)).y;
    let _e446 = r0_;
    oC0_.z = vec4((1f / _e446.wwww.w)).z;
    let _e456 = r0_;
    oC0_.w = _e456.xxxx.w;
    let _e462 = oC0_;
    return Output(_e462);
}
