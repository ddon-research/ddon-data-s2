struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e17 = v3_;
    let _e22 = textureSample(t0_, s0_, _e17.xy);
    r0_ = _e22;
    let _e25 = r0_;
    let _e28 = v1_;
    r0_.x = (_e25.wwww * _e28.wwww).x;
    let _e35 = r0_;
    let _e39 = c[3];
    r0_.y = (_e35.xxxx * _e39.wwww).y;
    let _e47 = c[3];
    r0_.w = _e47.wwww.w;
    let _e53 = r0_;
    let _e56 = r0_;
    let _e61 = c[1];
    r0_.x = ((_e53.xxxx * -(_e56.wwww)) + _e61.xxxx).x;
    let _e69 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e69.xxxx >= vec4(0f)));
    let _e89 = r1_;
    if ((((_e89.x < 0f) || (_e89.y < 0f)) || (_e89.z < 0f)) || (_e89.w < 0f)) {
        discard;
    }
    let _e109 = vPos;
    let _e111 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e109.xyyw);
    r0_.x = _e111.x;
    r0_.z = _e111.z;
    let _e118 = r0_;
    let _e121 = c[4];
    let _e123 = (_e118 * _e121.xyyw);
    r0_.x = _e123.x;
    r0_.z = _e123.z;
    let _e130 = r0_;
    let _e131 = _e130.xzzw;
    let _e136 = textureSample(t1_, s1_, _e131.xy);
    r1_ = _e136;
    let _e139 = r0_;
    let _e143 = c[2];
    let _e146 = r1_;
    r0_.x = ((_e139.yyyy * _e143.xxxx) + -(_e146.xxxx)).x;
    let _e155 = r0_;
    let _e159 = c[4];
    r0_.x = (_e155.xxxx + -(_e159.zzzz)).x;
    let _e167 = r0_;
    r1_ = (_e167.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e178 = r1_;
    if ((((_e178.x < 0f) || (_e178.y < 0f)) || (_e178.z < 0f)) || (_e178.w < 0f)) {
        discard;
    }
    let _e193 = c[4];
    r0_.z = _e193.zzzz.z;
    let _e199 = r0_;
    let _e203 = c[2];
    let _e206 = r0_;
    r0_.x = saturate(((_e199.yyyy * _e203.xxxx) + _e206.zzzz)).x;
    let _e215 = v0_;
    r0_.y = vec4((1f / _e215.yyyy.w)).y;
    let _e225 = r0_;
    let _e228 = v0_;
    r0_.y = (_e225.yyyy * _e228.xxxx).y;
    let _e235 = r0_;
    let _e239 = c[5];
    r1_ = (_e235.xxxx + -(_e239.zzzz));
    let _e245 = r1_;
    if ((((_e245.x < 0f) || (_e245.y < 0f)) || (_e245.z < 0f)) || (_e245.w < 0f)) {
        discard;
    }
    let _e259 = r0_;
    let _e261 = dpdx(_e259.yyyy);
    r0_.x = _e261.x;
    let _e266 = r0_;
    let _e268 = dpdy(_e266.yyyy);
    r0_.z = _e268.z;
    let _e273 = r0_;
    let _e277 = r0_;
    r0_.x = (abs(_e273.zzzz) + abs(_e277.xxxx)).x;
    let _e285 = r0_;
    let _e289 = c[5];
    let _e292 = r0_;
    r0_.x = ((_e285.xxxx * _e289.yyyy) + _e292.yyyy).x;
    let _e301 = c[6];
    let _e304 = v2_;
    let _e307 = (_e301.xxyz + -(_e304.xxyz));
    r0_.y = _e307.y;
    r0_.z = _e307.z;
    r0_.w = _e307.w;
    let _e316 = r0_;
    let _e319 = r0_;
    r0_.y = vec4(dot(_e316.yzww.xyz, _e319.yzww.xyz)).y;
    let _e329 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e329.yyyy.w))).y;
    let _e339 = r0_;
    r0_.y = vec4((1f / _e339.yyyy.w)).y;
    let _e349 = r0_;
    let _e353 = c[6];
    r0_.y = (_e349.yyyy * _e353.wwww).y;
    let _e360 = r0_;
    let _e364 = c[7];
    r0_.y = (_e360.yyyy * _e364.yyyy).y;
    let _e371 = r0_;
    let _e375 = c[7];
    let _e378 = r0_;
    r0_.x = ((_e371.xxxx * _e375.xxxx) + _e378.yyyy).x;
    let _e386 = r0_;
    let _e389 = r0_;
    r0_.y = (_e386.xxxx * _e389.xxxx).y;
    let _e396 = r0_;
    oC0_.x = _e396.x;
    oC0_.y = _e396.y;
    let _e408 = -(vec4<f32>(-1f, -0f, 0.5f, 1f).xyyx);
    oC0_.z = _e408.z;
    oC0_.w = _e408.w;
    let _e415 = oC0_;
    return Output(_e415);
}
