struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e15 = v2_;
    let _e20 = textureSample(t0_, s0_, _e15.xy);
    r0_ = _e20;
    let _e23 = r0_;
    let _e26 = v1_;
    r0_.x = (_e23.wwww * _e26.wwww).x;
    r1_.x = vec4<f32>(1f, -1f, -0f, 0.5f).xxxx.x;
    let _e42 = r1_;
    let _e46 = c[3];
    r0_.y = (_e42.xxxx + _e46.zzzz).y;
    let _e53 = r0_;
    r0_.y = vec4((1f / _e53.yyyy.w)).y;
    let _e64 = c[4];
    let _e67 = r0_;
    let _e70 = v0_;
    r0_.y = ((_e64.zzzz * _e67.yyyy) + -(_e70.yyyy)).y;
    let _e80 = c[8];
    r0_.z = vec4((1f / _e80.wwww.w)).z;
    let _e90 = r0_;
    let _e93 = r0_;
    r0_.y = (_e90.zzzz * abs(_e93.yyyy)).y;
    let _e101 = r0_;
    r1_.x = min(_e101.yyyy, vec4<f32>(1f, -1f, -0f, 0.5f).xxxx).x;
    let _e114 = r0_;
    let _e117 = r1_;
    r0_.x = (_e114.xxxx * _e117.xxxx).x;
    let _e124 = r0_;
    let _e128 = c[7];
    r0_.y = (_e124.xxxx * _e128.wwww).y;
    let _e136 = c[7];
    r0_.w = _e136.wwww.w;
    let _e142 = r0_;
    let _e145 = r0_;
    let _e150 = c[5];
    r0_.x = ((_e142.xxxx * -(_e145.wwww)) + _e150.xxxx).x;
    let _e158 = r0_;
    r1_ = select(vec4<f32>(1f, -1f, -0f, 0.5f).zzzz, vec4<f32>(1f, -1f, -0f, 0.5f).yyyy, (_e158.xxxx >= vec4(0f)));
    let _e178 = r1_;
    if ((((_e178.x < 0f) || (_e178.y < 0f)) || (_e178.z < 0f)) || (_e178.w < 0f)) {
        discard;
    }
    let _e198 = vPos;
    let _e200 = (vec4<f32>(1f, -1f, -0f, 0.5f).wwww + _e198.xyyw);
    r0_.x = _e200.x;
    r0_.z = _e200.z;
    let _e207 = r0_;
    let _e210 = c[9];
    let _e212 = (_e207 * _e210.xyyw);
    r0_.x = _e212.x;
    r0_.z = _e212.z;
    let _e219 = r0_;
    let _e220 = _e219.xzzw;
    let _e225 = textureSample(t1_, s1_, _e220.xy);
    r1_ = _e225;
    let _e228 = r0_;
    let _e232 = c[6];
    let _e235 = r1_;
    r0_.x = ((_e228.yyyy * _e232.xxxx) + -(_e235.xxxx)).x;
    let _e244 = r0_;
    let _e248 = c[9];
    r0_.x = (_e244.xxxx + -(_e248.zzzz)).x;
    let _e256 = r0_;
    r1_ = (_e256.xxxx + vec4<f32>(1f, -1f, -0f, 0.5f).xxxx);
    let _e267 = r1_;
    if ((((_e267.x < 0f) || (_e267.y < 0f)) || (_e267.z < 0f)) || (_e267.w < 0f)) {
        discard;
    }
    let _e282 = c[9];
    r0_.z = _e282.zzzz.z;
    let _e288 = r0_;
    let _e292 = c[6];
    let _e295 = r0_;
    r0_.x = saturate(((_e288.yyyy * _e292.xxxx) + _e295.zzzz)).x;
    let _e304 = v0_;
    r0_.y = vec4((1f / _e304.yyyy.w)).y;
    let _e314 = r0_;
    let _e317 = v0_;
    r0_.y = (_e314.yyyy * _e317.xxxx).y;
    let _e324 = r0_;
    let _e328 = c[10];
    r1_ = (_e324.xxxx + -(_e328.zzzz));
    let _e334 = r1_;
    if ((((_e334.x < 0f) || (_e334.y < 0f)) || (_e334.z < 0f)) || (_e334.w < 0f)) {
        discard;
    }
    let _e348 = r0_;
    let _e350 = dpdx(_e348.yyyy);
    r0_.x = _e350.x;
    let _e355 = r0_;
    let _e357 = dpdy(_e355.yyyy);
    r0_.z = _e357.z;
    let _e362 = r0_;
    let _e366 = r0_;
    r0_.x = (abs(_e362.zzzz) + abs(_e366.xxxx)).x;
    let _e374 = r0_;
    let _e378 = c[10];
    let _e381 = r0_;
    r0_.x = ((_e374.xxxx * _e378.yyyy) + _e381.yyyy).x;
    let _e389 = r0_;
    let _e392 = r0_;
    r0_.y = (_e389.xxxx * _e392.xxxx).y;
    let _e399 = r0_;
    oC0_.x = _e399.x;
    oC0_.y = _e399.y;
    let _e411 = -(vec4<f32>(1f, -1f, -0f, 0.5f).xyzy);
    oC0_.z = _e411.z;
    oC0_.w = _e411.w;
    let _e418 = oC0_;
    return Output(_e418);
}
