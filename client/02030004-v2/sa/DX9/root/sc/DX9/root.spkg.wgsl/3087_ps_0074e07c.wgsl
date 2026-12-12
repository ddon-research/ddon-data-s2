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
var<private> r2_: vec4<f32>;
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
    r0_ = (_e34.yyyy + -(_e38.wwww));
    let _e44 = r0_;
    if ((((_e44.x < 0f) || (_e44.y < 0f)) || (_e44.z < 0f)) || (_e44.w < 0f)) {
        discard;
    }
    let _e59 = c[9];
    let _e62 = v1_;
    let _e63 = (_e59.yyyy * _e62);
    r0_.x = _e63.x;
    r0_.y = _e63.y;
    r0_.z = _e63.z;
    let _e73 = c[8];
    r1_.x = _e73.x;
    r1_.y = _e73.y;
    r1_.z = _e73.z;
    let _e82 = r1_;
    let _e85 = c[9];
    let _e88 = r0_;
    let _e90 = ((_e82 * _e85.xxxx) + _e88);
    r0_.x = _e90.x;
    r0_.y = _e90.y;
    r0_.z = _e90.z;
    let _e99 = r0_;
    let _e102 = c[8];
    let _e104 = (_e99 + -(_e102));
    r0_.x = _e104.x;
    r0_.y = _e104.y;
    r0_.z = _e104.z;
    let _e113 = r0_;
    let _e116 = c[7];
    r0_ = vec4(dot(_e113.xyz, _e116.xyz));
    let _e123 = r0_;
    if ((((_e123.x < 0f) || (_e123.y < 0f)) || (_e123.z < 0f)) || (_e123.w < 0f)) {
        discard;
    }
    let _e143 = vPos;
    let _e144 = (vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx + _e143);
    r0_.x = _e144.x;
    r0_.y = _e144.y;
    let _e151 = r0_;
    let _e154 = c[10];
    let _e155 = (_e151 * _e154);
    r0_.x = _e155.x;
    r0_.y = _e155.y;
    let _e162 = r0_;
    let _e167 = textureSample(t2_, s2_, _e162.xy);
    r0_ = _e167;
    r0_.y = vec4<f32>(0.01f, 0.9980392f, 8f, 0.0866434f).yyyy.y;
    let _e180 = c[4];
    let _e183 = r0_;
    let _e186 = r0_;
    r0_.x = ((_e180.xxxx * _e183.yyyy) + -(_e186.xxxx)).x;
    let _e195 = r0_;
    let _e199 = c[10];
    r0_.x = (_e195.xxxx + -(_e199.zzzz)).x;
    let _e207 = r0_;
    r0_ = (_e207.xxxx + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz);
    let _e218 = r0_;
    if ((((_e218.x < 0f) || (_e218.y < 0f)) || (_e218.z < 0f)) || (_e218.w < 0f)) {
        discard;
    }
    let _e232 = v4_;
    let _e237 = textureSample(t0_, s0_, _e232.xy);
    r0_ = _e237;
    let _e240 = r0_;
    let _e248 = (_e240.wyzw + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).yyyy);
    r0_.x = _e248.x;
    r0_.y = _e248.y;
    let _e255 = r0_;
    let _e257 = r0_;
    let _e258 = (_e255 + _e257);
    r0_.x = _e258.x;
    r0_.y = _e258.y;
    let _e265 = r0_;
    let _e268 = r0_;
    r0_.z = ((_e265.xxxx * -(_e268.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz).z;
    let _e283 = r0_;
    let _e286 = r0_;
    let _e290 = r0_;
    r0_.z = ((_e283.yyyy * -(_e286.yyyy)) + _e290.zzzz).z;
    let _e298 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e298.zzzz.w))).w;
    let _e308 = r0_;
    r0_.z = (-(_e308.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).wwww).z;
    let _e322 = r0_;
    r0_.w = vec4((1f / _e322.wwww.w)).w;
    let _e332 = r0_;
    let _e341 = r0_;
    r0_.z = select(_e341.wwww, vec4<f32>(0.01f, 0.9980392f, 8f, 0.0866434f).xxxx, (_e332.zzzz >= vec4(0f))).z;
    let _e351 = vFace;
    let _e353 = v0_;
    let _e356 = v0_;
    let _e360 = select(_e356, -(_e353), (_e351 >= vec4(0f)));
    r1_.x = _e360.x;
    r1_.y = _e360.y;
    r1_.z = _e360.z;
    let _e369 = r0_;
    let _e372 = v3_;
    let _e373 = (_e369.yyyy * _e372);
    r2_.x = _e373.x;
    r2_.y = _e373.y;
    r2_.z = _e373.z;
    let _e382 = v2_;
    let _e385 = r0_;
    let _e388 = r2_;
    let _e391 = ((_e382.xyzz * _e385.xxxx) + _e388.xyzz);
    r0_.x = _e391.x;
    r0_.y = _e391.y;
    r0_.w = _e391.w;
    let _e400 = r1_;
    let _e402 = r0_;
    let _e405 = r0_;
    let _e408 = ((_e400 * _e402.zzzz) + _e405.xyww);
    r0_.x = _e408.x;
    r0_.y = _e408.y;
    r0_.z = _e408.z;
    let _e417 = r0_;
    let _e424 = _e417.xyz;
    let _e428 = (_e417 * vec4(inverseSqrt(dot(_e424, _e424))));
    r1_.x = _e428.x;
    r1_.y = _e428.y;
    r1_.z = _e428.z;
    let _e437 = r1_;
    let _e441 = c[2];
    let _e442 = (_e437.yyyy * _e441);
    r0_.x = _e442.x;
    r0_.y = _e442.y;
    r0_.z = _e442.z;
    let _e451 = r1_;
    let _e455 = c[1];
    let _e457 = r0_;
    let _e459 = ((_e451.xxxx * _e455) + _e457);
    r0_.x = _e459.x;
    r0_.y = _e459.y;
    r0_.z = _e459.z;
    let _e468 = r1_;
    let _e472 = c[3];
    let _e474 = r0_;
    let _e476 = ((_e468.zzzz * _e472) + _e474);
    r0_.x = _e476.x;
    r0_.y = _e476.y;
    r0_.z = _e476.z;
    let _e485 = r0_;
    r0_.z = ((_e485.zzzz * vec4<f32>(0.01f, 0.9980392f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.01f, 0.9980392f, 8f, 0.0866434f).zzzz).z;
    let _e505 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e505.zzzz.w))).z;
    let _e515 = r0_;
    let _e517 = r0_;
    let _e526 = ((_e515 * _e517.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx);
    oC0_.x = _e526.x;
    oC0_.y = _e526.y;
    let _e534 = c[5];
    r0_.x = vec4(log2(abs(_e534.wwww.w))).x;
    let _e544 = r0_;
    oC0_.z = saturate((_e544.xxxx * vec4<f32>(0.01f, 0.9980392f, 8f, 0.0866434f).wwww)).z;
    let _e559 = c[11];
    oC0_.w = _e559.xxxx.w;
    let _e565 = oC0_;
    return Output(_e565);
}
