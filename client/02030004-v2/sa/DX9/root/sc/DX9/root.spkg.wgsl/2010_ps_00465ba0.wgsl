struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e14 = c[3];
    let _e16 = abs(_e14.yzzw);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r1_.x = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx.x;
    let _e33 = c[3];
    let _e36 = r1_;
    if (_e33.yyyy.x == _e36.xxxx.x) {
        let _e42 = vPos;
        let _e57 = ((_e42.xxyx * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xyyx) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xzzy);
        r1_.y = _e57.y;
        r1_.z = _e57.z;
        r1_.w = _e57.w;
        let _e66 = v1_;
        r2_.x = _e66.x;
        r2_.y = _e66.y;
        r2_.z = _e66.z;
    } else {
        let _e79 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r1_.y = _e79.y;
        r1_.z = _e79.z;
        r1_.w = _e79.w;
        let _e92 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r2_.x = _e92.x;
        r2_.y = _e92.y;
        r2_.z = _e92.z;
    }
    let _e101 = vPos;
    let _e116 = ((_e101.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxw) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).zzyw);
    r3_.x = _e116.x;
    r3_.y = _e116.y;
    r3_.z = _e116.z;
    let _e125 = r0_;
    let _e129 = r1_;
    let _e132 = r3_;
    let _e137 = select(_e132.xyzz, _e129.yzzw, (-(_e125.xxxx) >= vec4(0f)));
    r3_.x = _e137.x;
    r3_.y = _e137.y;
    r3_.w = _e137.w;
    let _e146 = r0_;
    let _e150 = r2_;
    let _e153 = v1_;
    let _e158 = select(_e153.xyyz, _e150.xyyz, (-(_e146.xxxx) >= vec4(0f)));
    r0_.x = _e158.x;
    r0_.z = _e158.z;
    r0_.w = _e158.w;
    let _e168 = c[3];
    let _e171 = r1_;
    if (_e168.zzzz.x == _e171.xxxx.x) {
        r3_.z = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy.z;
        let _e186 = r3_;
        r1_ = _e186;
        let _e189 = r0_;
        let _e190 = _e189.xzww;
        r2_.x = _e190.x;
        r2_.y = _e190.y;
        r2_.z = _e190.z;
    } else {
        r1_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        let _e210 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r2_.x = _e210.x;
        r2_.y = _e210.y;
        r2_.z = _e210.z;
    }
    let _e219 = r3_;
    r3_ = ((_e219.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxy) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxyx);
    let _e237 = r0_;
    let _e241 = r1_;
    let _e243 = r3_;
    r1_ = select(_e243, _e241, (-(_e237.yyyy) >= vec4(0f)));
    let _e250 = r0_;
    let _e254 = r2_;
    let _e256 = r0_;
    let _e261 = select(_e256.xzww, _e254, (-(_e250.yyyy) >= vec4(0f)));
    r0_.x = _e261.x;
    r0_.y = _e261.y;
    r0_.z = _e261.z;
    let _e270 = r0_;
    let _e273 = c[6];
    let _e275 = (_e270 * _e273.yyyy);
    r0_.x = _e275.x;
    r0_.y = _e275.y;
    r0_.z = _e275.z;
    let _e285 = c[5];
    r2_.x = _e285.x;
    r2_.y = _e285.y;
    r2_.z = _e285.z;
    let _e294 = r2_;
    let _e297 = c[6];
    let _e300 = r0_;
    let _e302 = ((_e294 * _e297.xxxx) + _e300);
    r0_.x = _e302.x;
    r0_.y = _e302.y;
    r0_.z = _e302.z;
    let _e311 = r0_;
    let _e314 = c[5];
    let _e316 = (_e311 + -(_e314));
    r0_.x = _e316.x;
    r0_.y = _e316.y;
    r0_.z = _e316.z;
    let _e325 = r0_;
    let _e328 = c[4];
    r0_ = vec4(dot(_e325.xyz, _e328.xyz));
    let _e335 = r0_;
    if ((((_e335.x < 0f) || (_e335.y < 0f)) || (_e335.z < 0f)) || (_e335.w < 0f)) {
        discard;
    }
    let _e349 = r1_;
    let _e353 = c[2];
    r0_.x = (_e349.zzzz * _e353.xxxx).x;
    let _e360 = r1_;
    let _e364 = c[7];
    let _e366 = (_e360.xxyw * _e364.xxyw);
    r0_.y = _e366.y;
    r0_.z = _e366.z;
    let _e373 = r0_;
    let _e374 = _e373.yzzw;
    let _e379 = textureSample(t0_, s0_, _e374.xy);
    r2_ = _e379;
    let _e382 = r0_;
    let _e385 = r1_;
    let _e388 = r2_;
    r0_.x = ((_e382.xxxx * _e385.wwww) + -(_e388.xxxx)).x;
    let _e397 = r0_;
    let _e401 = c[7];
    r0_.x = (_e397.xxxx + -(_e401.zzzz)).x;
    let _e409 = r0_;
    r0_ = (_e409.xxxx + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy);
    let _e420 = r0_;
    if ((((_e420.x < 0f) || (_e420.y < 0f)) || (_e420.z < 0f)) || (_e420.w < 0f)) {
        discard;
    }
    let _e434 = v0_;
    r0_.x = vec4((1f / _e434.yyyy.w)).x;
    let _e444 = r0_;
    let _e447 = v0_;
    r0_.x = (_e444.xxxx * _e447.xxxx).x;
    let _e454 = r0_;
    let _e461 = (_e454.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e461.x;
    r0_.y = _e461.y;
    r0_.z = _e461.z;
    let _e470 = r0_;
    let _e471 = fract(_e470);
    r0_.x = _e471.x;
    r0_.y = _e471.y;
    r0_.z = _e471.z;
    let _e480 = r0_;
    let _e490 = r0_;
    let _e492 = ((_e480.yzzw * -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).wwxw)) + _e490);
    oC0_.x = _e492.x;
    oC0_.y = _e492.y;
    oC0_.z = _e492.z;
    let _e502 = c[1];
    oC0_.w = _e502.yyyy.w;
    let _e508 = oC0_;
    return Output(_e508);
}
