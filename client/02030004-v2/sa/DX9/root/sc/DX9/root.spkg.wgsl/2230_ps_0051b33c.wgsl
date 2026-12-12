struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> vPos: vec4<f32>;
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
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e28 = v5_;
    let _e33 = textureSample(t1_, s1_, _e28.xy);
    r0_ = _e33;
    let _e36 = v5_;
    let _e41 = textureSample(t2_, s2_, _e36.xy);
    r1_ = _e41;
    let _e44 = r1_;
    let _e48 = c[8];
    r1_ = (_e44.yyyy + -(_e48.wwww));
    let _e54 = r1_;
    if ((((_e54.x < 0f) || (_e54.y < 0f)) || (_e54.z < 0f)) || (_e54.w < 0f)) {
        discard;
    }
    let _e68 = r0_;
    let _e71 = v0_;
    r0_.x = (_e68.wwww * _e71.wwww).x;
    let _e79 = c[11];
    let _e82 = v2_;
    let _e84 = (_e79.yyyy * _e82.xxyz);
    r0_.y = _e84.y;
    r0_.z = _e84.z;
    r0_.w = _e84.w;
    let _e94 = c[10];
    r1_.x = _e94.x;
    r1_.y = _e94.y;
    r1_.z = _e94.z;
    let _e103 = r1_;
    let _e107 = c[11];
    let _e110 = r0_;
    let _e112 = ((_e103.xxyz * _e107.xxxx) + _e110);
    r0_.y = _e112.y;
    r0_.z = _e112.z;
    r0_.w = _e112.w;
    let _e121 = r0_;
    let _e124 = c[10];
    let _e127 = (_e121 + -(_e124.xxyz));
    r0_.y = _e127.y;
    r0_.z = _e127.z;
    r0_.w = _e127.w;
    let _e136 = r0_;
    let _e140 = c[9];
    r1_ = vec4(dot(_e136.yzww.xyz, _e140.xyz));
    let _e147 = r1_;
    if ((((_e147.x < 0f) || (_e147.y < 0f)) || (_e147.z < 0f)) || (_e147.w < 0f)) {
        discard;
    }
    r1_.x = vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).xxxx.x;
    let _e170 = r0_;
    let _e174 = c[6];
    let _e177 = r1_;
    r0_.x = saturate(((_e170.xxxx * _e174.wwww) + _e177.xxxx)).x;
    let _e186 = r0_;
    let _e191 = c[4];
    r0_.y = (-(_e186.xxxx) + _e191.xxxx).y;
    let _e198 = r0_;
    r1_ = select(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz, vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy, (_e198.yyyy >= vec4(0f)));
    let _e218 = r1_;
    if ((((_e218.x < 0f) || (_e218.y < 0f)) || (_e218.z < 0f)) || (_e218.w < 0f)) {
        discard;
    }
    let _e238 = vPos;
    let _e240 = (vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww + _e238.xxyw);
    r0_.y = _e240.y;
    r0_.z = _e240.z;
    let _e247 = r0_;
    let _e250 = c[12];
    let _e252 = (_e247 * _e250.xxyw);
    r0_.y = _e252.y;
    r0_.z = _e252.z;
    let _e259 = r0_;
    let _e260 = _e259.yzzw;
    let _e265 = textureSample(t3_, s3_, _e260.xy);
    r1_ = _e265;
    let _e268 = r0_;
    let _e272 = c[5];
    let _e275 = r1_;
    r0_.x = ((_e268.xxxx * _e272.xxxx) + -(_e275.xxxx)).x;
    let _e284 = r0_;
    let _e288 = c[12];
    r0_.x = (_e284.xxxx + -(_e288.zzzz)).x;
    let _e296 = r0_;
    r0_ = (_e296.xxxx + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy));
    let _e308 = r0_;
    if ((((_e308.x < 0f) || (_e308.y < 0f)) || (_e308.z < 0f)) || (_e308.w < 0f)) {
        discard;
    }
    let _e322 = vFace;
    let _e324 = v1_;
    let _e327 = v1_;
    let _e331 = select(_e327, -(_e324), (_e322 >= vec4(0f)));
    r0_.x = _e331.x;
    r0_.y = _e331.y;
    r0_.z = _e331.z;
    let _e340 = v5_;
    let _e345 = textureSample(t0_, s0_, _e340.xy);
    r1_ = _e345;
    let _e348 = r1_;
    let _e356 = (_e348.wyzw + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).xxxx);
    r1_.x = _e356.x;
    r1_.y = _e356.y;
    let _e363 = r1_;
    let _e365 = r1_;
    let _e366 = (_e363 + _e365);
    r1_.x = _e366.x;
    r1_.y = _e366.y;
    let _e373 = r1_;
    let _e376 = r1_;
    r0_.w = ((_e373.xxxx * -(_e376.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy)).w;
    let _e392 = r1_;
    let _e395 = r1_;
    let _e399 = r0_;
    r0_.w = ((_e392.yyyy * -(_e395.yyyy)) + _e399.wwww).w;
    let _e407 = r0_;
    r1_.z = (-(_e407.wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).yyyy).z;
    let _e421 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e421.wwww.w))).w;
    let _e431 = r0_;
    r0_.w = vec4((1f / _e431.wwww.w)).w;
    let _e441 = r1_;
    let _e450 = r0_;
    r0_.w = select(_e450.wwww, vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).zzzz, (_e441.zzzz >= vec4(0f))).w;
    let _e460 = r1_;
    let _e463 = v4_;
    let _e465 = (_e460.yyyy * _e463.xxyz);
    r1_.y = _e465.y;
    r1_.z = _e465.z;
    r1_.w = _e465.w;
    let _e474 = v3_;
    let _e476 = r1_;
    let _e479 = r1_;
    let _e482 = ((_e474 * _e476.xxxx) + _e479.yzww);
    r1_.x = _e482.x;
    r1_.y = _e482.y;
    r1_.z = _e482.z;
    let _e491 = r0_;
    let _e493 = r0_;
    let _e496 = r1_;
    let _e498 = ((_e491 * _e493.wwww) + _e496);
    r0_.x = _e498.x;
    r0_.y = _e498.y;
    r0_.z = _e498.z;
    let _e507 = r0_;
    let _e514 = _e507.xyz;
    let _e518 = (_e507 * vec4(inverseSqrt(dot(_e514, _e514))));
    r1_.x = _e518.x;
    r1_.y = _e518.y;
    r1_.z = _e518.z;
    let _e527 = r1_;
    let _e531 = c[2];
    let _e532 = (_e527.yyyy * _e531);
    r0_.x = _e532.x;
    r0_.y = _e532.y;
    r0_.z = _e532.z;
    let _e541 = r1_;
    let _e545 = c[1];
    let _e547 = r0_;
    let _e549 = ((_e541.xxxx * _e545) + _e547);
    r0_.x = _e549.x;
    r0_.y = _e549.y;
    r0_.z = _e549.z;
    let _e558 = r1_;
    let _e562 = c[3];
    let _e564 = r0_;
    let _e566 = ((_e558.zzzz * _e562) + _e564);
    r0_.x = _e566.x;
    r0_.y = _e566.y;
    r0_.z = _e566.z;
    let _e575 = r0_;
    r0_.z = ((_e575.zzzz * vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww).z;
    let _e595 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e595.zzzz.w))).z;
    let _e605 = r0_;
    let _e607 = r0_;
    let _e616 = ((_e605 * _e607.zzzz) + vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww);
    oC0_.x = _e616.x;
    oC0_.y = _e616.y;
    let _e624 = c[7];
    r0_.x = vec4(log2(abs(_e624.wwww.w))).x;
    let _e634 = r0_;
    oC0_.z = saturate((_e634.xxxx * vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).xxxx)).z;
    r0_.y = vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).yyyy.y;
    let _e657 = r0_;
    let _e661 = c[13];
    oC0_.w = (_e657.yyyy + _e661.xxxx).w;
    let _e668 = oC0_;
    return Output(_e668);
}
