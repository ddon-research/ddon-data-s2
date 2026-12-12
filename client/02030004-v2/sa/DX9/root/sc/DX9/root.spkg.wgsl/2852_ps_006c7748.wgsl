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
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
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
    r1_.x = vec4<f32>(1f, -1f, -0f, 0.5f).xxxx.x;
    let _e44 = r1_;
    let _e48 = c[3];
    r0_.y = (_e44.xxxx + _e48.zzzz).y;
    let _e55 = r0_;
    r0_.y = vec4((1f / _e55.yyyy.w)).y;
    let _e66 = c[4];
    let _e69 = r0_;
    let _e72 = v0_;
    r0_.y = ((_e66.zzzz * _e69.yyyy) + -(_e72.yyyy)).y;
    let _e82 = c[8];
    r0_.z = vec4((1f / _e82.wwww.w)).z;
    let _e92 = r0_;
    let _e95 = r0_;
    r0_.y = (_e92.zzzz * abs(_e95.yyyy)).y;
    let _e103 = r0_;
    r1_.x = min(_e103.yyyy, vec4<f32>(1f, -1f, -0f, 0.5f).xxxx).x;
    let _e116 = r0_;
    let _e119 = r1_;
    r0_.x = (_e116.xxxx * _e119.xxxx).x;
    let _e126 = r0_;
    let _e130 = c[7];
    r0_.y = (_e126.xxxx * _e130.wwww).y;
    let _e138 = c[7];
    r0_.w = _e138.wwww.w;
    let _e144 = r0_;
    let _e147 = r0_;
    let _e152 = c[5];
    r0_.x = ((_e144.xxxx * -(_e147.wwww)) + _e152.xxxx).x;
    let _e160 = r0_;
    r1_ = select(vec4<f32>(1f, -1f, -0f, 0.5f).zzzz, vec4<f32>(1f, -1f, -0f, 0.5f).yyyy, (_e160.xxxx >= vec4(0f)));
    let _e180 = r1_;
    if ((((_e180.x < 0f) || (_e180.y < 0f)) || (_e180.z < 0f)) || (_e180.w < 0f)) {
        discard;
    }
    let _e200 = vPos;
    let _e202 = (vec4<f32>(1f, -1f, -0f, 0.5f).wwww + _e200.xyyw);
    r0_.x = _e202.x;
    r0_.z = _e202.z;
    let _e209 = r0_;
    let _e212 = c[9];
    let _e214 = (_e209 * _e212.xyyw);
    r0_.x = _e214.x;
    r0_.z = _e214.z;
    let _e221 = r0_;
    let _e222 = _e221.xzzw;
    let _e227 = textureSample(t1_, s1_, _e222.xy);
    r1_ = _e227;
    let _e230 = r0_;
    let _e234 = c[6];
    let _e237 = r1_;
    r0_.x = ((_e230.yyyy * _e234.xxxx) + -(_e237.xxxx)).x;
    let _e246 = r0_;
    let _e250 = c[9];
    r0_.x = (_e246.xxxx + -(_e250.zzzz)).x;
    let _e258 = r0_;
    r1_ = (_e258.xxxx + vec4<f32>(1f, -1f, -0f, 0.5f).xxxx);
    let _e269 = r1_;
    if ((((_e269.x < 0f) || (_e269.y < 0f)) || (_e269.z < 0f)) || (_e269.w < 0f)) {
        discard;
    }
    let _e284 = c[9];
    r0_.z = _e284.zzzz.z;
    let _e290 = r0_;
    let _e294 = c[6];
    let _e297 = r0_;
    r0_.x = saturate(((_e290.yyyy * _e294.xxxx) + _e297.zzzz)).x;
    let _e306 = v0_;
    r0_.y = vec4((1f / _e306.yyyy.w)).y;
    let _e316 = r0_;
    let _e319 = v0_;
    r0_.y = (_e316.yyyy * _e319.xxxx).y;
    let _e326 = r0_;
    let _e330 = c[10];
    r1_ = (_e326.xxxx + -(_e330.zzzz));
    let _e336 = r1_;
    if ((((_e336.x < 0f) || (_e336.y < 0f)) || (_e336.z < 0f)) || (_e336.w < 0f)) {
        discard;
    }
    let _e350 = r0_;
    let _e352 = dpdx(_e350.yyyy);
    r0_.x = _e352.x;
    let _e357 = r0_;
    let _e359 = dpdy(_e357.yyyy);
    r0_.z = _e359.z;
    let _e364 = r0_;
    let _e368 = r0_;
    r0_.x = (abs(_e364.zzzz) + abs(_e368.xxxx)).x;
    let _e376 = r0_;
    let _e380 = c[10];
    let _e383 = r0_;
    r0_.x = ((_e376.xxxx * _e380.yyyy) + _e383.yyyy).x;
    let _e392 = c[11];
    let _e395 = v2_;
    let _e398 = (_e392.xxyz + -(_e395.xxyz));
    r0_.y = _e398.y;
    r0_.z = _e398.z;
    r0_.w = _e398.w;
    let _e407 = r0_;
    let _e410 = r0_;
    r0_.y = vec4(dot(_e407.yzww.xyz, _e410.yzww.xyz)).y;
    let _e420 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e420.yyyy.w))).y;
    let _e430 = r0_;
    r0_.y = vec4((1f / _e430.yyyy.w)).y;
    let _e440 = r0_;
    let _e444 = c[11];
    r0_.y = (_e440.yyyy * _e444.wwww).y;
    let _e451 = r0_;
    let _e455 = c[12];
    r0_.y = (_e451.yyyy * _e455.yyyy).y;
    let _e462 = r0_;
    let _e466 = c[12];
    let _e469 = r0_;
    r0_.x = ((_e462.xxxx * _e466.xxxx) + _e469.yyyy).x;
    let _e477 = r0_;
    let _e480 = r0_;
    r0_.y = (_e477.xxxx * _e480.xxxx).y;
    let _e487 = r0_;
    oC0_.x = _e487.x;
    oC0_.y = _e487.y;
    let _e499 = -(vec4<f32>(1f, -1f, -0f, 0.5f).xyzy);
    oC0_.z = _e499.z;
    oC0_.w = _e499.w;
    let _e506 = oC0_;
    return Output(_e506);
}
