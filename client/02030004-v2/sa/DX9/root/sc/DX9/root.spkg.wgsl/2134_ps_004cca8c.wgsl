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
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(8) 
var t4_: texture_2d<f32>;
@group(1) @binding(9) 
var s4_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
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
    let _e33 = textureSample(t2_, s2_, _e28.xy);
    r0_ = _e33;
    let _e36 = v5_;
    let _e41 = textureSample(t3_, s3_, _e36.xy);
    r1_ = _e41;
    let _e44 = r1_;
    let _e48 = c[9];
    r1_ = (_e44.yyyy + -(_e48.wwww));
    let _e54 = r1_;
    if ((((_e54.x < 0f) || (_e54.y < 0f)) || (_e54.z < 0f)) || (_e54.w < 0f)) {
        discard;
    }
    let _e68 = r0_;
    let _e71 = v0_;
    r0_.x = (_e68.wwww * _e71.wwww).x;
    let _e79 = c[12];
    let _e82 = v2_;
    let _e84 = (_e79.yyyy * _e82.xxyz);
    r0_.y = _e84.y;
    r0_.z = _e84.z;
    r0_.w = _e84.w;
    let _e94 = c[11];
    r1_.x = _e94.x;
    r1_.y = _e94.y;
    r1_.z = _e94.z;
    let _e103 = r1_;
    let _e107 = c[12];
    let _e110 = r0_;
    let _e112 = ((_e103.xxyz * _e107.xxxx) + _e110);
    r0_.y = _e112.y;
    r0_.z = _e112.z;
    r0_.w = _e112.w;
    let _e121 = r0_;
    let _e124 = c[11];
    let _e127 = (_e121 + -(_e124.xxyz));
    r0_.y = _e127.y;
    r0_.z = _e127.z;
    r0_.w = _e127.w;
    let _e136 = r0_;
    let _e140 = c[10];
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
    let _e250 = c[13];
    let _e252 = (_e247 * _e250.xxyw);
    r0_.y = _e252.y;
    r0_.z = _e252.z;
    let _e259 = r0_;
    let _e260 = _e259.yzzw;
    let _e265 = textureSample(t4_, s4_, _e260.xy);
    r1_ = _e265;
    let _e268 = r0_;
    let _e272 = c[5];
    let _e275 = r1_;
    r0_.x = ((_e268.xxxx * _e272.xxxx) + -(_e275.xxxx)).x;
    let _e284 = r0_;
    let _e288 = c[13];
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
    let _e356 = (_e348.wyzw + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).xxxx);
    r1_.x = _e356.x;
    r1_.y = _e356.y;
    let _e364 = c[7];
    let _e367 = v5_;
    let _e369 = (_e364.yyyy * _e367.xyxy);
    r1_.z = _e369.z;
    r1_.w = _e369.w;
    let _e376 = r1_;
    let _e377 = _e376.zwzw;
    let _e382 = textureSample(t1_, s1_, _e377.xy);
    r2_ = _e382;
    let _e385 = r2_;
    let _e393 = (_e385.xywy + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).xxxx);
    r1_.z = _e393.z;
    r1_.w = _e393.w;
    let _e400 = r1_;
    let _e403 = c[7];
    let _e405 = (_e400 * _e403.xxxx);
    r1_.z = _e405.z;
    r1_.w = _e405.w;
    let _e412 = r1_;
    let _e414 = r1_;
    let _e415 = (_e412 + _e414);
    r1_.z = _e415.z;
    r1_.w = _e415.w;
    let _e422 = r1_;
    let _e430 = r1_;
    let _e433 = ((_e422 * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).yyyy) + _e430.zwzw);
    r1_.x = _e433.x;
    r1_.y = _e433.y;
    let _e440 = r1_;
    let _e443 = r1_;
    r0_.w = ((_e440.xxxx * -(_e443.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy)).w;
    let _e459 = r1_;
    let _e462 = r1_;
    let _e466 = r0_;
    r0_.w = ((_e459.yyyy * -(_e462.yyyy)) + _e466.wwww).w;
    let _e474 = r0_;
    r1_.z = max(_e474.wwww, -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz)).z;
    let _e488 = r1_;
    r0_.w = vec4(inverseSqrt(abs(_e488.zzzz.w))).w;
    let _e498 = r0_;
    r0_.w = vec4((1f / _e498.wwww.w)).w;
    let _e508 = r1_;
    let _e511 = v4_;
    let _e513 = (_e508.yyyy * _e511.xxyz);
    r1_.y = _e513.y;
    r1_.z = _e513.z;
    r1_.w = _e513.w;
    let _e522 = v3_;
    let _e524 = r1_;
    let _e527 = r1_;
    let _e530 = ((_e522 * _e524.xxxx) + _e527.yzww);
    r1_.x = _e530.x;
    r1_.y = _e530.y;
    r1_.z = _e530.z;
    let _e539 = r0_;
    let _e541 = r0_;
    let _e544 = r1_;
    let _e546 = ((_e539 * _e541.wwww) + _e544);
    r0_.x = _e546.x;
    r0_.y = _e546.y;
    r0_.z = _e546.z;
    let _e555 = r0_;
    let _e562 = _e555.xyz;
    let _e566 = (_e555 * vec4(inverseSqrt(dot(_e562, _e562))));
    r1_.x = _e566.x;
    r1_.y = _e566.y;
    r1_.z = _e566.z;
    let _e575 = r1_;
    let _e579 = c[2];
    let _e580 = (_e575.yyyy * _e579);
    r0_.x = _e580.x;
    r0_.y = _e580.y;
    r0_.z = _e580.z;
    let _e589 = r1_;
    let _e593 = c[1];
    let _e595 = r0_;
    let _e597 = ((_e589.xxxx * _e593) + _e595);
    r0_.x = _e597.x;
    r0_.y = _e597.y;
    r0_.z = _e597.z;
    let _e606 = r1_;
    let _e610 = c[3];
    let _e612 = r0_;
    let _e614 = ((_e606.zzzz * _e610) + _e612);
    r0_.x = _e614.x;
    r0_.y = _e614.y;
    r0_.z = _e614.z;
    let _e623 = r0_;
    r0_.z = ((_e623.zzzz * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).zzzz) + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).zzzz).z;
    let _e643 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e643.zzzz.w))).z;
    let _e653 = r0_;
    let _e655 = r0_;
    let _e664 = ((_e653 * _e655.zzzz) + vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww);
    oC0_.x = _e664.x;
    oC0_.y = _e664.y;
    let _e672 = c[8];
    r0_.x = vec4(log2(abs(_e672.wwww.w))).x;
    let _e682 = r0_;
    oC0_.z = saturate((_e682.xxxx * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).wwww)).z;
    let _e697 = c[14];
    r0_.x = _e697.xxxx.x;
    let _e703 = r0_;
    oC0_.w = (_e703.xxxx + vec4<f32>(0.5019608f, 0f, 0f, 0f).xxxx).w;
    let _e716 = oC0_;
    return Output(_e716);
}
