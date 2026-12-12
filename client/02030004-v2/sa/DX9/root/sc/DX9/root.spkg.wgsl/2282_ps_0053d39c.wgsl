struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e20 = v5_;
    let _e25 = textureSample(t1_, s1_, _e20.xy);
    r0_ = _e25;
    let _e28 = v5_;
    let _e33 = textureSample(t2_, s2_, _e28.xy);
    r1_ = _e33;
    let _e36 = r1_;
    let _e40 = c[7];
    r1_ = (_e36.yyyy + -(_e40.wwww));
    let _e46 = r1_;
    if ((((_e46.x < 0f) || (_e46.y < 0f)) || (_e46.z < 0f)) || (_e46.w < 0f)) {
        discard;
    }
    let _e60 = r0_;
    let _e63 = v0_;
    r0_.x = (_e60.wwww * _e63.wwww).x;
    let _e71 = c[10];
    let _e74 = v2_;
    let _e76 = (_e71.yyyy * _e74.xxyz);
    r0_.y = _e76.y;
    r0_.z = _e76.z;
    r0_.w = _e76.w;
    let _e86 = c[9];
    r1_.x = _e86.x;
    r1_.y = _e86.y;
    r1_.z = _e86.z;
    let _e95 = r1_;
    let _e99 = c[10];
    let _e102 = r0_;
    let _e104 = ((_e95.xxyz * _e99.xxxx) + _e102);
    r0_.y = _e104.y;
    r0_.z = _e104.z;
    r0_.w = _e104.w;
    let _e113 = r0_;
    let _e116 = c[9];
    let _e119 = (_e113 + -(_e116.xxyz));
    r0_.y = _e119.y;
    r0_.z = _e119.z;
    r0_.w = _e119.w;
    let _e128 = r0_;
    let _e132 = c[8];
    r1_ = vec4(dot(_e128.yzww.xyz, _e132.xyz));
    let _e139 = r1_;
    if ((((_e139.x < 0f) || (_e139.y < 0f)) || (_e139.z < 0f)) || (_e139.w < 0f)) {
        discard;
    }
    r1_.x = vec4<f32>(-0.0019607844f, -1f, -0f, -0.49803922f).xxxx.x;
    let _e162 = r0_;
    let _e166 = c[5];
    let _e169 = r1_;
    r0_.x = saturate(((_e162.xxxx * _e166.wwww) + _e169.xxxx)).x;
    let _e178 = r0_;
    let _e183 = c[4];
    r0_.x = (-(_e178.xxxx) + _e183.xxxx).x;
    let _e190 = r0_;
    r0_ = select(vec4<f32>(-0.0019607844f, -1f, -0f, -0.49803922f).zzzz, vec4<f32>(-0.0019607844f, -1f, -0f, -0.49803922f).yyyy, (_e190.xxxx >= vec4(0f)));
    let _e210 = r0_;
    if ((((_e210.x < 0f) || (_e210.y < 0f)) || (_e210.z < 0f)) || (_e210.w < 0f)) {
        discard;
    }
    let _e224 = vFace;
    let _e226 = v1_;
    let _e229 = v1_;
    let _e233 = select(_e229, -(_e226), (_e224 >= vec4(0f)));
    r0_.x = _e233.x;
    r0_.y = _e233.y;
    r0_.z = _e233.z;
    let _e242 = v5_;
    let _e247 = textureSample(t0_, s0_, _e242.xy);
    r1_ = _e247;
    let _e250 = r1_;
    let _e258 = (_e250.wyzw + vec4<f32>(-0.0019607844f, -1f, -0f, -0.49803922f).wwww);
    r1_.x = _e258.x;
    r1_.y = _e258.y;
    let _e265 = r1_;
    let _e267 = r1_;
    let _e268 = (_e265 + _e267);
    r1_.x = _e268.x;
    r1_.y = _e268.y;
    let _e275 = r1_;
    let _e278 = r1_;
    r0_.w = ((_e275.xxxx * -(_e278.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, -0.49803922f).yyyy)).w;
    let _e294 = r1_;
    let _e297 = r1_;
    let _e301 = r0_;
    r0_.w = ((_e294.yyyy * -(_e297.yyyy)) + _e301.wwww).w;
    let _e309 = r0_;
    r1_.z = (-(_e309.wwww) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).xxxx).z;
    let _e323 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e323.wwww.w))).w;
    let _e333 = r0_;
    r0_.w = vec4((1f / _e333.wwww.w)).w;
    let _e343 = r1_;
    let _e352 = r0_;
    r0_.w = select(_e352.wwww, vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).yyyy, (_e343.zzzz >= vec4(0f))).w;
    let _e362 = r1_;
    let _e365 = v4_;
    let _e367 = (_e362.yyyy * _e365.xxyz);
    r1_.y = _e367.y;
    r1_.z = _e367.z;
    r1_.w = _e367.w;
    let _e376 = v3_;
    let _e378 = r1_;
    let _e381 = r1_;
    let _e384 = ((_e376 * _e378.xxxx) + _e381.yzww);
    r1_.x = _e384.x;
    r1_.y = _e384.y;
    r1_.z = _e384.z;
    let _e393 = r0_;
    let _e395 = r0_;
    let _e398 = r1_;
    let _e400 = ((_e393 * _e395.wwww) + _e398);
    r0_.x = _e400.x;
    r0_.y = _e400.y;
    r0_.z = _e400.z;
    let _e409 = r0_;
    let _e416 = _e409.xyz;
    let _e420 = (_e409 * vec4(inverseSqrt(dot(_e416, _e416))));
    r1_.x = _e420.x;
    r1_.y = _e420.y;
    r1_.z = _e420.z;
    let _e429 = r1_;
    let _e433 = c[2];
    let _e434 = (_e429.yyyy * _e433);
    r0_.x = _e434.x;
    r0_.y = _e434.y;
    r0_.z = _e434.z;
    let _e443 = r1_;
    let _e447 = c[1];
    let _e449 = r0_;
    let _e451 = ((_e443.xxxx * _e447) + _e449);
    r0_.x = _e451.x;
    r0_.y = _e451.y;
    r0_.z = _e451.z;
    let _e460 = r1_;
    let _e464 = c[3];
    let _e466 = r0_;
    let _e468 = ((_e460.zzzz * _e464) + _e466);
    r0_.x = _e468.x;
    r0_.y = _e468.y;
    r0_.z = _e468.z;
    let _e477 = r0_;
    r0_.z = ((_e477.zzzz * vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).zzzz) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).zzzz).z;
    let _e497 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e497.zzzz.w))).z;
    let _e507 = r0_;
    let _e509 = r0_;
    let _e518 = ((_e507 * _e509.zzzz) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).wwww);
    oC0_.x = _e518.x;
    oC0_.y = _e518.y;
    let _e526 = c[6];
    r0_.x = vec4(log2(abs(_e526.wwww.w))).x;
    let _e536 = r0_;
    oC0_.z = saturate((_e536.xxxx * vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).xxxx)).z;
    r0_.y = vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).yyyy.y;
    let _e559 = r0_;
    let _e563 = c[11];
    oC0_.w = (_e559.yyyy + _e563.xxxx).w;
    let _e570 = oC0_;
    return Output(_e570);
}
