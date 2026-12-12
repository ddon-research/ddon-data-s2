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
    let _e29 = c[3];
    r0_.x = (_e25.wwww * _e29.wwww).x;
    let _e37 = c[3];
    r1_.w = _e37.wwww.w;
    let _e43 = r0_;
    let _e46 = r1_;
    let _e51 = c[1];
    r0_.y = ((_e43.wwww * -(_e46.wwww)) + _e51.xxxx).y;
    let _e59 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e59.yyyy >= vec4(0f)));
    let _e79 = r1_;
    if ((((_e79.x < 0f) || (_e79.y < 0f)) || (_e79.z < 0f)) || (_e79.w < 0f)) {
        discard;
    }
    let _e99 = vPos;
    let _e101 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e99.xxyw);
    r0_.y = _e101.y;
    r0_.z = _e101.z;
    let _e108 = r0_;
    let _e112 = c[2];
    r0_.x = (_e108.xxxx * _e112.xxxx).x;
    let _e119 = r0_;
    let _e122 = c[4];
    let _e124 = (_e119 * _e122.xxyw);
    r0_.y = _e124.y;
    r0_.z = _e124.z;
    let _e131 = r0_;
    let _e132 = _e131.yzzw;
    let _e137 = textureSample(t1_, s1_, _e132.xy);
    r1_ = _e137;
    let _e140 = r0_;
    let _e143 = v1_;
    let _e146 = r1_;
    r0_.y = ((_e140.xxxx * _e143.wwww) + -(_e146.xxxx)).y;
    let _e155 = r0_;
    let _e159 = c[4];
    r0_.y = (_e155.yyyy + -(_e159.zzzz)).y;
    let _e167 = r0_;
    r1_ = (_e167.yyyy + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e178 = r1_;
    if ((((_e178.x < 0f) || (_e178.y < 0f)) || (_e178.z < 0f)) || (_e178.w < 0f)) {
        discard;
    }
    let _e192 = r0_;
    let _e195 = v1_;
    let _e199 = c[4];
    r0_.x = saturate(((_e192.xxxx * _e195.wwww) + _e199.zzzz)).x;
    let _e208 = v0_;
    r0_.y = vec4((1f / _e208.yyyy.w)).y;
    let _e218 = r0_;
    let _e221 = v0_;
    r0_.y = (_e218.yyyy * _e221.xxxx).y;
    let _e228 = r0_;
    let _e232 = c[5];
    r1_ = (_e228.xxxx + -(_e232.zzzz));
    let _e238 = r1_;
    if ((((_e238.x < 0f) || (_e238.y < 0f)) || (_e238.z < 0f)) || (_e238.w < 0f)) {
        discard;
    }
    let _e252 = r0_;
    let _e254 = dpdx(_e252.yyyy);
    r0_.x = _e254.x;
    let _e259 = r0_;
    let _e261 = dpdy(_e259.yyyy);
    r0_.z = _e261.z;
    let _e266 = r0_;
    let _e270 = r0_;
    r0_.x = (abs(_e266.zzzz) + abs(_e270.xxxx)).x;
    let _e278 = r0_;
    let _e282 = c[5];
    let _e285 = r0_;
    r0_.x = ((_e278.xxxx * _e282.yyyy) + _e285.yyyy).x;
    let _e294 = c[6];
    let _e297 = v2_;
    let _e300 = (_e294.xxyz + -(_e297.xxyz));
    r0_.y = _e300.y;
    r0_.z = _e300.z;
    r0_.w = _e300.w;
    let _e309 = r0_;
    let _e312 = r0_;
    r0_.y = vec4(dot(_e309.yzww.xyz, _e312.yzww.xyz)).y;
    let _e322 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e322.yyyy.w))).y;
    let _e332 = r0_;
    r0_.y = vec4((1f / _e332.yyyy.w)).y;
    let _e342 = r0_;
    let _e346 = c[6];
    r0_.y = (_e342.yyyy * _e346.wwww).y;
    let _e353 = r0_;
    let _e357 = c[7];
    r0_.y = (_e353.yyyy * _e357.yyyy).y;
    let _e364 = r0_;
    let _e368 = c[7];
    let _e371 = r0_;
    r0_.x = ((_e364.xxxx * _e368.xxxx) + _e371.yyyy).x;
    let _e379 = r0_;
    let _e382 = r0_;
    r0_.y = (_e379.xxxx * _e382.xxxx).y;
    let _e389 = r0_;
    oC0_.x = _e389.x;
    oC0_.y = _e389.y;
    let _e401 = -(vec4<f32>(-1f, -0f, 0.5f, 1f).xyyx);
    oC0_.z = _e401.z;
    oC0_.w = _e401.w;
    let _e408 = oC0_;
    return Output(_e408);
}
