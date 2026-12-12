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
    let _e341 = _e340.zwzw;
    let _e346 = textureSample(t0_, s0_, _e341.xy);
    r1_ = _e346;
    let _e349 = r1_;
    let _e357 = (_e349.wyzw + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).xxxx);
    r1_.x = _e357.x;
    r1_.y = _e357.y;
    let _e365 = c[7];
    let _e368 = v5_;
    let _e370 = (_e365.yyyy * _e368.xyxy);
    r1_.z = _e370.z;
    r1_.w = _e370.w;
    let _e377 = r1_;
    let _e378 = _e377.zwzw;
    let _e383 = textureSample(t1_, s1_, _e378.xy);
    r2_ = _e383;
    let _e386 = r2_;
    let _e394 = (_e386.xywy + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).xxxx);
    r1_.z = _e394.z;
    r1_.w = _e394.w;
    let _e401 = r1_;
    let _e404 = c[7];
    let _e406 = (_e401 * _e404.xxxx);
    r1_.z = _e406.z;
    r1_.w = _e406.w;
    let _e413 = r1_;
    let _e415 = r1_;
    let _e416 = (_e413 + _e415);
    r1_.z = _e416.z;
    r1_.w = _e416.w;
    let _e423 = r1_;
    let _e431 = r1_;
    let _e434 = ((_e423 * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).yyyy) + _e431.zwzw);
    r1_.x = _e434.x;
    r1_.y = _e434.y;
    let _e441 = r1_;
    let _e444 = r1_;
    r0_.w = ((_e441.xxxx * -(_e444.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy)).w;
    let _e460 = r1_;
    let _e463 = r1_;
    let _e467 = r0_;
    r0_.w = ((_e460.yyyy * -(_e463.yyyy)) + _e467.wwww).w;
    let _e475 = r0_;
    r1_.z = max(_e475.wwww, -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz)).z;
    let _e489 = r1_;
    r0_.w = vec4(inverseSqrt(abs(_e489.zzzz.w))).w;
    let _e499 = r0_;
    r0_.w = vec4((1f / _e499.wwww.w)).w;
    let _e509 = r1_;
    let _e512 = v4_;
    let _e514 = (_e509.yyyy * _e512.xxyz);
    r1_.y = _e514.y;
    r1_.z = _e514.z;
    r1_.w = _e514.w;
    let _e523 = v3_;
    let _e525 = r1_;
    let _e528 = r1_;
    let _e531 = ((_e523 * _e525.xxxx) + _e528.yzww);
    r1_.x = _e531.x;
    r1_.y = _e531.y;
    r1_.z = _e531.z;
    let _e540 = r0_;
    let _e542 = r0_;
    let _e545 = r1_;
    let _e547 = ((_e540 * _e542.wwww) + _e545);
    r0_.x = _e547.x;
    r0_.y = _e547.y;
    r0_.z = _e547.z;
    let _e556 = r0_;
    let _e563 = _e556.xyz;
    let _e567 = (_e556 * vec4(inverseSqrt(dot(_e563, _e563))));
    r1_.x = _e567.x;
    r1_.y = _e567.y;
    r1_.z = _e567.z;
    let _e576 = r1_;
    let _e580 = c[2];
    let _e581 = (_e576.yyyy * _e580);
    r0_.x = _e581.x;
    r0_.y = _e581.y;
    r0_.z = _e581.z;
    let _e590 = r1_;
    let _e594 = c[1];
    let _e596 = r0_;
    let _e598 = ((_e590.xxxx * _e594) + _e596);
    r0_.x = _e598.x;
    r0_.y = _e598.y;
    r0_.z = _e598.z;
    let _e607 = r1_;
    let _e611 = c[3];
    let _e613 = r0_;
    let _e615 = ((_e607.zzzz * _e611) + _e613);
    r0_.x = _e615.x;
    r0_.y = _e615.y;
    r0_.z = _e615.z;
    let _e624 = r0_;
    r0_.z = ((_e624.zzzz * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).zzzz) + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).zzzz).z;
    let _e644 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e644.zzzz.w))).z;
    let _e654 = r0_;
    let _e656 = r0_;
    let _e665 = ((_e654 * _e656.zzzz) + vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww);
    oC0_.x = _e665.x;
    oC0_.y = _e665.y;
    let _e673 = c[8];
    r0_.x = vec4(log2(abs(_e673.wwww.w))).x;
    let _e683 = r0_;
    oC0_.z = saturate((_e683.xxxx * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).wwww)).z;
    let _e698 = c[14];
    r0_.x = _e698.xxxx.x;
    let _e704 = r0_;
    oC0_.w = (_e704.xxxx + vec4<f32>(0.5019608f, 0f, 0f, 0f).xxxx).w;
    let _e717 = oC0_;
    return Output(_e717);
}
