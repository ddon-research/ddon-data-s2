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
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(8) 
var t4_: texture_2d<f32>;
@group(1) @binding(9) 
var s4_: sampler;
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
    let _e29 = _e28.zwzw;
    let _e34 = textureSample(t1_, s1_, _e29.xy);
    r0_ = _e34;
    let _e37 = r0_;
    let _e41 = c[7];
    let _e45 = c[7];
    let _e47 = ((_e37.yyyy * _e41.zwzw) + _e45);
    r0_.x = _e47.x;
    r0_.y = _e47.y;
    let _e54 = r0_;
    let _e56 = v5_;
    let _e57 = (_e54 + _e56);
    r0_.x = _e57.x;
    r0_.y = _e57.y;
    let _e64 = r0_;
    let _e69 = textureSample(t2_, s2_, _e64.xy);
    r1_ = _e69;
    let _e72 = v5_;
    let _e77 = textureSample(t3_, s3_, _e72.xy);
    r2_ = _e77;
    let _e80 = r2_;
    let _e84 = c[9];
    r2_ = (_e80.yyyy + -(_e84.wwww));
    let _e90 = r2_;
    if ((((_e90.x < 0f) || (_e90.y < 0f)) || (_e90.z < 0f)) || (_e90.w < 0f)) {
        discard;
    }
    let _e104 = r1_;
    let _e107 = v0_;
    r0_.z = (_e104.wwww * _e107.wwww).z;
    let _e115 = c[12];
    let _e118 = v2_;
    let _e119 = (_e115.yyyy * _e118);
    r1_.x = _e119.x;
    r1_.y = _e119.y;
    r1_.z = _e119.z;
    let _e129 = c[11];
    r2_.x = _e129.x;
    r2_.y = _e129.y;
    r2_.z = _e129.z;
    let _e138 = r2_;
    let _e141 = c[12];
    let _e144 = r1_;
    let _e146 = ((_e138 * _e141.xxxx) + _e144);
    r1_.x = _e146.x;
    r1_.y = _e146.y;
    r1_.z = _e146.z;
    let _e155 = r1_;
    let _e158 = c[11];
    let _e160 = (_e155 + -(_e158));
    r1_.x = _e160.x;
    r1_.y = _e160.y;
    r1_.z = _e160.z;
    let _e169 = r1_;
    let _e172 = c[10];
    r1_ = vec4(dot(_e169.xyz, _e172.xyz));
    let _e179 = r1_;
    if ((((_e179.x < 0f) || (_e179.y < 0f)) || (_e179.z < 0f)) || (_e179.w < 0f)) {
        discard;
    }
    r1_.x = vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).xxxx.x;
    let _e202 = r0_;
    let _e206 = c[6];
    let _e209 = r1_;
    r0_.z = saturate(((_e202.zzzz * _e206.wwww) + _e209.xxxx)).z;
    let _e218 = r0_;
    let _e223 = c[4];
    r0_.w = (-(_e218.zzzz) + _e223.xxxx).w;
    let _e230 = r0_;
    r1_ = select(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz, vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy, (_e230.wwww >= vec4(0f)));
    let _e250 = r1_;
    if ((((_e250.x < 0f) || (_e250.y < 0f)) || (_e250.z < 0f)) || (_e250.w < 0f)) {
        discard;
    }
    let _e270 = vPos;
    let _e271 = (vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww + _e270);
    r1_.x = _e271.x;
    r1_.y = _e271.y;
    let _e278 = r1_;
    let _e281 = c[13];
    let _e282 = (_e278 * _e281);
    r1_.x = _e282.x;
    r1_.y = _e282.y;
    let _e289 = r1_;
    let _e294 = textureSample(t4_, s4_, _e289.xy);
    r1_ = _e294;
    let _e297 = r0_;
    let _e301 = c[5];
    let _e304 = r1_;
    r0_.z = ((_e297.zzzz * _e301.xxxx) + -(_e304.xxxx)).z;
    let _e313 = r0_;
    let _e317 = c[13];
    r0_.z = (_e313.zzzz + -(_e317.zzzz)).z;
    let _e325 = r0_;
    r1_ = (_e325.zzzz + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy));
    let _e337 = r1_;
    if ((((_e337.x < 0f) || (_e337.y < 0f)) || (_e337.z < 0f)) || (_e337.w < 0f)) {
        discard;
    }
    let _e351 = vFace;
    let _e353 = v1_;
    let _e356 = v1_;
    let _e360 = select(_e356, -(_e353), (_e351 >= vec4(0f)));
    r1_.x = _e360.x;
    r1_.y = _e360.y;
    r1_.z = _e360.z;
    let _e369 = r0_;
    let _e374 = textureSample(t0_, s0_, _e369.xy);
    r0_ = _e374;
    let _e377 = r0_;
    let _e385 = (_e377.wyzw + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).xxxx);
    r0_.x = _e385.x;
    r0_.y = _e385.y;
    let _e392 = r0_;
    let _e394 = r0_;
    let _e395 = (_e392 + _e394);
    r0_.x = _e395.x;
    r0_.y = _e395.y;
    let _e402 = r0_;
    let _e405 = r0_;
    r0_.z = ((_e402.xxxx * -(_e405.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy)).z;
    let _e421 = r0_;
    let _e424 = r0_;
    let _e428 = r0_;
    r0_.z = ((_e421.yyyy * -(_e424.yyyy)) + _e428.zzzz).z;
    let _e436 = r0_;
    r0_.w = (-(_e436.zzzz) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).yyyy).w;
    let _e450 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e450.zzzz.w))).z;
    let _e460 = r0_;
    r0_.z = vec4((1f / _e460.zzzz.w)).z;
    let _e470 = r0_;
    let _e479 = r0_;
    r0_.z = select(_e479.zzzz, vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).zzzz, (_e470.wwww >= vec4(0f))).z;
    let _e489 = r0_;
    let _e492 = v4_;
    let _e493 = (_e489.yyyy * _e492);
    r2_.x = _e493.x;
    r2_.y = _e493.y;
    r2_.z = _e493.z;
    let _e502 = v3_;
    let _e505 = r0_;
    let _e508 = r2_;
    let _e511 = ((_e502.xyzz * _e505.xxxx) + _e508.xyzz);
    r0_.x = _e511.x;
    r0_.y = _e511.y;
    r0_.w = _e511.w;
    let _e520 = r1_;
    let _e522 = r0_;
    let _e525 = r0_;
    let _e528 = ((_e520 * _e522.zzzz) + _e525.xyww);
    r0_.x = _e528.x;
    r0_.y = _e528.y;
    r0_.z = _e528.z;
    let _e537 = r0_;
    let _e544 = _e537.xyz;
    let _e548 = (_e537 * vec4(inverseSqrt(dot(_e544, _e544))));
    r1_.x = _e548.x;
    r1_.y = _e548.y;
    r1_.z = _e548.z;
    let _e557 = r1_;
    let _e561 = c[2];
    let _e562 = (_e557.yyyy * _e561);
    r0_.x = _e562.x;
    r0_.y = _e562.y;
    r0_.z = _e562.z;
    let _e571 = r1_;
    let _e575 = c[1];
    let _e577 = r0_;
    let _e579 = ((_e571.xxxx * _e575) + _e577);
    r0_.x = _e579.x;
    r0_.y = _e579.y;
    r0_.z = _e579.z;
    let _e588 = r1_;
    let _e592 = c[3];
    let _e594 = r0_;
    let _e596 = ((_e588.zzzz * _e592) + _e594);
    r0_.x = _e596.x;
    r0_.y = _e596.y;
    r0_.z = _e596.z;
    let _e605 = r0_;
    r0_.z = ((_e605.zzzz * vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww).z;
    let _e625 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e625.zzzz.w))).z;
    let _e635 = r0_;
    let _e637 = r0_;
    let _e646 = ((_e635 * _e637.zzzz) + vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww);
    oC0_.x = _e646.x;
    oC0_.y = _e646.y;
    let _e654 = c[8];
    r0_.x = vec4(log2(abs(_e654.wwww.w))).x;
    let _e664 = r0_;
    oC0_.z = saturate((_e664.xxxx * vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).xxxx)).z;
    r0_.y = vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).yyyy.y;
    let _e687 = r0_;
    let _e691 = c[14];
    oC0_.w = (_e687.yyyy + _e691.xxxx).w;
    let _e698 = oC0_;
    return Output(_e698);
}
