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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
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
    let _e25 = v3_;
    let _e30 = textureSample(t1_, s1_, _e25.xy);
    r1_ = _e30;
    let _e33 = r1_;
    let _e37 = c[4];
    r1_ = (_e33.wwww + -(_e37.wwww));
    let _e43 = r1_;
    if ((((_e43.x < 0f) || (_e43.y < 0f)) || (_e43.z < 0f)) || (_e43.w < 0f)) {
        discard;
    }
    let _e57 = r0_;
    let _e60 = v1_;
    r0_.x = (_e57.wwww * _e60.wwww).x;
    let _e67 = r0_;
    let _e71 = c[3];
    r0_.y = (_e67.xxxx * _e71.wwww).y;
    let _e79 = c[3];
    r0_.w = _e79.wwww.w;
    let _e85 = r0_;
    let _e88 = r0_;
    let _e93 = c[1];
    r0_.x = ((_e85.xxxx * -(_e88.wwww)) + _e93.xxxx).x;
    let _e101 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e101.xxxx >= vec4(0f)));
    let _e121 = r1_;
    if ((((_e121.x < 0f) || (_e121.y < 0f)) || (_e121.z < 0f)) || (_e121.w < 0f)) {
        discard;
    }
    let _e141 = vPos;
    let _e143 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e141.xyyw);
    r0_.x = _e143.x;
    r0_.z = _e143.z;
    let _e150 = r0_;
    let _e153 = c[5];
    let _e155 = (_e150 * _e153.xyyw);
    r0_.x = _e155.x;
    r0_.z = _e155.z;
    let _e162 = r0_;
    let _e163 = _e162.xzzw;
    let _e168 = textureSample(t2_, s2_, _e163.xy);
    r1_ = _e168;
    let _e171 = r0_;
    let _e175 = c[2];
    let _e178 = r1_;
    r0_.x = ((_e171.yyyy * _e175.xxxx) + -(_e178.xxxx)).x;
    let _e187 = r0_;
    let _e191 = c[5];
    r0_.x = (_e187.xxxx + -(_e191.zzzz)).x;
    let _e199 = r0_;
    r1_ = (_e199.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e210 = r1_;
    if ((((_e210.x < 0f) || (_e210.y < 0f)) || (_e210.z < 0f)) || (_e210.w < 0f)) {
        discard;
    }
    let _e225 = c[5];
    r0_.z = _e225.zzzz.z;
    let _e231 = r0_;
    let _e235 = c[2];
    let _e238 = r0_;
    r0_.x = saturate(((_e231.yyyy * _e235.xxxx) + _e238.zzzz)).x;
    let _e247 = v0_;
    r0_.y = vec4((1f / _e247.yyyy.w)).y;
    let _e257 = r0_;
    let _e260 = v0_;
    r0_.y = (_e257.yyyy * _e260.xxxx).y;
    let _e267 = r0_;
    let _e271 = c[6];
    r1_ = (_e267.xxxx + -(_e271.zzzz));
    let _e277 = r1_;
    if ((((_e277.x < 0f) || (_e277.y < 0f)) || (_e277.z < 0f)) || (_e277.w < 0f)) {
        discard;
    }
    let _e291 = r0_;
    let _e293 = dpdx(_e291.yyyy);
    r0_.x = _e293.x;
    let _e298 = r0_;
    let _e300 = dpdy(_e298.yyyy);
    r0_.z = _e300.z;
    let _e305 = r0_;
    let _e309 = r0_;
    r0_.x = (abs(_e305.zzzz) + abs(_e309.xxxx)).x;
    let _e317 = r0_;
    let _e321 = c[6];
    let _e324 = r0_;
    r0_.x = ((_e317.xxxx * _e321.yyyy) + _e324.yyyy).x;
    let _e333 = c[7];
    let _e336 = v2_;
    let _e339 = (_e333.xxyz + -(_e336.xxyz));
    r0_.y = _e339.y;
    r0_.z = _e339.z;
    r0_.w = _e339.w;
    let _e348 = r0_;
    let _e351 = r0_;
    r0_.y = vec4(dot(_e348.yzww.xyz, _e351.yzww.xyz)).y;
    let _e361 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e361.yyyy.w))).y;
    let _e371 = r0_;
    r0_.y = vec4((1f / _e371.yyyy.w)).y;
    let _e381 = r0_;
    let _e385 = c[7];
    r0_.y = (_e381.yyyy * _e385.wwww).y;
    let _e392 = r0_;
    let _e396 = c[8];
    r0_.y = (_e392.yyyy * _e396.yyyy).y;
    let _e403 = r0_;
    let _e407 = c[8];
    let _e410 = r0_;
    r0_.x = ((_e403.xxxx * _e407.xxxx) + _e410.yyyy).x;
    let _e418 = r0_;
    let _e421 = r0_;
    r0_.y = (_e418.xxxx * _e421.xxxx).y;
    let _e428 = r0_;
    oC0_.x = _e428.x;
    oC0_.y = _e428.y;
    let _e440 = -(vec4<f32>(-1f, -0f, 0.5f, 1f).xyyx);
    oC0_.z = _e440.z;
    oC0_.w = _e440.w;
    let _e447 = oC0_;
    return Output(_e447);
}
