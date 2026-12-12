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
    r1_ = ((_e51 * vec4<f32>(2f, 1f, -1f, 0f).xxxy) + vec4<f32>(2f, 1f, -1f, 0f).zzzw);
    let _e68 = r1_;
    let _e70 = v0_;
    r1_ = (_e68 * _e70);
    let _e74 = r0_;
    let _e79 = textureSample(t1_, s1_, _e74.xy);
    r0_ = _e79;
    let _e82 = r0_;
    r0_.x = vec4(dot(_e82.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e97 = r0_;
    let _e101 = c[3];
    r0_.x = (_e97.xxxx + _e101.zzzz).x;
    let _e108 = r0_;
    r0_.x = vec4((1f / _e108.xxxx.w)).x;
    let _e119 = c[4];
    let _e122 = r0_;
    let _e125 = v2_;
    r0_.x = ((_e119.zzzz * _e122.xxxx) + -(_e125.zzzz)).x;
    let _e134 = r0_;
    let _e138 = v1_;
    r0_.x = (abs(_e134.xxxx) * _e138.wwww).x;
    let _e145 = r0_;
    r2_.x = min(_e145.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e158 = r1_;
    let _e161 = r2_;
    r0_.x = (_e158.wwww * _e161.xxxx).x;
    let _e168 = r1_;
    let _e171 = r2_;
    let _e176 = c[7];
    r0_.y = ((_e168.wwww * -(_e171.xxxx)) + _e176.xxxx).y;
    let _e184 = r0_;
    r2_ = select(-(vec4<f32>(2f, 1f, -1f, 0f).wwww), -(vec4<f32>(2f, 1f, -1f, 0f).yyyy), (_e184.yyyy >= vec4(0f)));
    let _e206 = r2_;
    if ((((_e206.x < 0f) || (_e206.y < 0f)) || (_e206.z < 0f)) || (_e206.w < 0f)) {
        discard;
    }
    let _e220 = r0_;
    let _e223 = r1_;
    let _e225 = (_e220.xxxx * _e223.xxyz);
    r0_.y = _e225.y;
    r0_.z = _e225.z;
    r0_.w = _e225.w;
    let _e234 = r0_;
    let _e237 = c[5];
    let _e239 = (_e234 * _e237.xxxx);
    r0_.y = _e239.y;
    r0_.z = _e239.z;
    r0_.w = _e239.w;
    let _e248 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e248.yyyy.w))).y;
    let _e258 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e258.zzzz.w))).z;
    let _e268 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e268.wwww.w))).w;
    let _e278 = r0_;
    oC0_.x = vec4((1f / _e278.yyyy.w)).x;
    let _e288 = r0_;
    oC0_.y = vec4((1f / _e288.zzzz.w)).y;
    let _e298 = r0_;
    oC0_.z = vec4((1f / _e298.wwww.w)).z;
    let _e308 = r0_;
    oC0_.w = _e308.xxxx.w;
    let _e314 = oC0_;
    return Output(_e314);
}
