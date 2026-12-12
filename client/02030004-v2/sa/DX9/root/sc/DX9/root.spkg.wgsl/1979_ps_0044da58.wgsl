struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e26 = v4_;
    let _e31 = textureSample(t1_, s1_, _e26.xy);
    r0_ = _e31;
    let _e34 = r0_;
    let _e38 = c[6];
    r0_.x = (_e34.wwww * _e38.wwww).x;
    let _e46 = c[6];
    r1_.w = _e46.wwww.w;
    let _e52 = r0_;
    let _e55 = r1_;
    let _e60 = c[4];
    r0_.y = ((_e52.wwww * -(_e55.wwww)) + _e60.xxxx).y;
    let _e68 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e68.yyyy >= vec4(0f)));
    let _e88 = r1_;
    if ((((_e88.x < 0f) || (_e88.y < 0f)) || (_e88.z < 0f)) || (_e88.w < 0f)) {
        discard;
    }
    let _e108 = vPos;
    let _e110 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e108.xxyw);
    r0_.y = _e110.y;
    r0_.z = _e110.z;
    let _e117 = r0_;
    let _e121 = c[5];
    r0_.x = (_e117.xxxx * _e121.xxxx).x;
    let _e128 = r0_;
    let _e131 = c[8];
    let _e133 = (_e128 * _e131.xxyw);
    r0_.y = _e133.y;
    r0_.z = _e133.z;
    let _e140 = r0_;
    let _e141 = _e140.yzzw;
    let _e146 = textureSample(t2_, s2_, _e141.xy);
    r1_ = _e146;
    let _e149 = r0_;
    let _e152 = v0_;
    let _e155 = r1_;
    r0_.x = ((_e149.xxxx * _e152.wwww) + -(_e155.xxxx)).x;
    let _e164 = r0_;
    let _e168 = c[8];
    r0_.x = (_e164.xxxx + -(_e168.zzzz)).x;
    let _e176 = r0_;
    r0_ = (_e176.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e187 = r0_;
    if ((((_e187.x < 0f) || (_e187.y < 0f)) || (_e187.z < 0f)) || (_e187.w < 0f)) {
        discard;
    }
    let _e201 = vFace;
    let _e203 = v1_;
    let _e206 = v1_;
    let _e210 = select(_e206, -(_e203), (_e201 >= vec4(0f)));
    r0_.x = _e210.x;
    r0_.y = _e210.y;
    r0_.z = _e210.z;
    let _e219 = v4_;
    let _e224 = textureSample(t0_, s0_, _e219.xy);
    r1_ = _e224;
    let _e227 = r1_;
    let _e235 = (_e227.wyzw + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).xxxx);
    r1_.x = _e235.x;
    r1_.y = _e235.y;
    let _e242 = r1_;
    let _e244 = r1_;
    let _e245 = (_e242 + _e244);
    r1_.x = _e245.x;
    r1_.y = _e245.y;
    let _e252 = r1_;
    let _e255 = r1_;
    r0_.w = ((_e252.xxxx * -(_e255.xxxx)) + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww).w;
    let _e270 = r1_;
    let _e273 = r1_;
    let _e277 = r0_;
    r0_.w = ((_e270.yyyy * -(_e273.yyyy)) + _e277.wwww).w;
    let _e285 = r0_;
    r1_.z = (-(_e285.wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).yyyy).z;
    let _e299 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e299.wwww.w))).w;
    let _e309 = r0_;
    r0_.w = vec4((1f / _e309.wwww.w)).w;
    let _e319 = r1_;
    let _e328 = r0_;
    r0_.w = select(_e328.wwww, vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).zzzz, (_e319.zzzz >= vec4(0f))).w;
    let _e338 = r1_;
    let _e341 = v3_;
    let _e343 = (_e338.yyyy * _e341.xxyz);
    r1_.y = _e343.y;
    r1_.z = _e343.z;
    r1_.w = _e343.w;
    let _e352 = v2_;
    let _e354 = r1_;
    let _e357 = r1_;
    let _e360 = ((_e352 * _e354.xxxx) + _e357.yzww);
    r1_.x = _e360.x;
    r1_.y = _e360.y;
    r1_.z = _e360.z;
    let _e369 = r0_;
    let _e371 = r0_;
    let _e374 = r1_;
    let _e376 = ((_e369 * _e371.wwww) + _e374);
    r0_.x = _e376.x;
    r0_.y = _e376.y;
    r0_.z = _e376.z;
    let _e385 = r0_;
    let _e392 = _e385.xyz;
    let _e396 = (_e385 * vec4(inverseSqrt(dot(_e392, _e392))));
    r1_.x = _e396.x;
    r1_.y = _e396.y;
    r1_.z = _e396.z;
    let _e405 = r1_;
    let _e409 = c[2];
    let _e410 = (_e405.yyyy * _e409);
    r0_.x = _e410.x;
    r0_.y = _e410.y;
    r0_.z = _e410.z;
    let _e419 = r1_;
    let _e423 = c[1];
    let _e425 = r0_;
    let _e427 = ((_e419.xxxx * _e423) + _e425);
    r0_.x = _e427.x;
    r0_.y = _e427.y;
    r0_.z = _e427.z;
    let _e436 = r1_;
    let _e440 = c[3];
    let _e442 = r0_;
    let _e444 = ((_e436.zzzz * _e440) + _e442);
    r0_.x = _e444.x;
    r0_.y = _e444.y;
    r0_.z = _e444.z;
    let _e453 = r0_;
    r0_.z = ((_e453.zzzz * vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww).z;
    let _e473 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e473.zzzz.w))).z;
    let _e483 = r0_;
    let _e485 = r0_;
    let _e494 = ((_e483 * _e485.zzzz) + vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz);
    oC0_.x = _e494.x;
    oC0_.y = _e494.y;
    let _e502 = c[7];
    r0_.x = vec4(log2(abs(_e502.wwww.w))).x;
    let _e512 = r0_;
    oC0_.z = saturate((_e512.xxxx * vec4<f32>(0.0866434f, 0f, 0f, 0f).xxxx)).z;
    let _e527 = c[9];
    oC0_.w = _e527.xxxx.w;
    let _e533 = oC0_;
    return Output(_e533);
}
