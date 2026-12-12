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
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(8) 
var t4_: texture_2d<f32>;
@group(1) @binding(9) 
var s4_: sampler;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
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
    let _e33 = textureSample(t0_, s0_, _e28.xy);
    r0_ = _e33;
    let _e36 = v5_;
    let _e41 = textureSample(t1_, s1_, _e36.xy);
    r1_ = _e41;
    let _e44 = r0_;
    let _e48 = c[7];
    r2_ = (_e44.wwww + -(_e48.wwww));
    let _e54 = r2_;
    if ((((_e54.x < 0f) || (_e54.y < 0f)) || (_e54.z < 0f)) || (_e54.w < 0f)) {
        discard;
    }
    let _e68 = r1_;
    let _e71 = v0_;
    r0_.x = (_e68.wwww * _e71.wwww).x;
    let _e79 = c[12];
    let _e82 = v2_;
    let _e83 = (_e79.yyyy * _e82);
    r1_.x = _e83.x;
    r1_.y = _e83.y;
    r1_.z = _e83.z;
    let _e93 = c[11];
    r2_.x = _e93.x;
    r2_.y = _e93.y;
    r2_.z = _e93.z;
    let _e102 = r2_;
    let _e105 = c[12];
    let _e108 = r1_;
    let _e110 = ((_e102 * _e105.xxxx) + _e108);
    r1_.x = _e110.x;
    r1_.y = _e110.y;
    r1_.z = _e110.z;
    let _e119 = r1_;
    let _e122 = c[11];
    let _e124 = (_e119 + -(_e122));
    r1_.x = _e124.x;
    r1_.y = _e124.y;
    r1_.z = _e124.z;
    let _e133 = r1_;
    let _e136 = c[10];
    r1_ = vec4(dot(_e133.xyz, _e136.xyz));
    let _e143 = r1_;
    if ((((_e143.x < 0f) || (_e143.y < 0f)) || (_e143.z < 0f)) || (_e143.w < 0f)) {
        discard;
    }
    r1_.x = vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).xxxx.x;
    let _e166 = r0_;
    let _e170 = c[6];
    let _e173 = r1_;
    r0_.x = saturate(((_e166.xxxx * _e170.wwww) + _e173.xxxx)).x;
    let _e182 = r0_;
    let _e187 = c[4];
    r0_.y = (-(_e182.xxxx) + _e187.xxxx).y;
    let _e194 = r0_;
    r1_ = select(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz, vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy, (_e194.yyyy >= vec4(0f)));
    let _e214 = r1_;
    if ((((_e214.x < 0f) || (_e214.y < 0f)) || (_e214.z < 0f)) || (_e214.w < 0f)) {
        discard;
    }
    let _e234 = vPos;
    let _e236 = (vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww + _e234.xxyw);
    r0_.y = _e236.y;
    r0_.z = _e236.z;
    let _e243 = r0_;
    let _e246 = c[13];
    let _e248 = (_e243 * _e246.xxyw);
    r0_.y = _e248.y;
    r0_.z = _e248.z;
    let _e255 = r0_;
    let _e256 = _e255.yzzw;
    let _e261 = textureSample(t4_, s4_, _e256.xy);
    r1_ = _e261;
    let _e264 = r0_;
    let _e268 = c[5];
    let _e271 = r1_;
    r0_.x = ((_e264.xxxx * _e268.xxxx) + -(_e271.xxxx)).x;
    let _e280 = r0_;
    let _e284 = c[13];
    r0_.x = (_e280.xxxx + -(_e284.zzzz)).x;
    let _e292 = r0_;
    r1_ = (_e292.xxxx + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy));
    let _e304 = r1_;
    if ((((_e304.x < 0f) || (_e304.y < 0f)) || (_e304.z < 0f)) || (_e304.w < 0f)) {
        discard;
    }
    let _e318 = vFace;
    let _e320 = v1_;
    let _e323 = v1_;
    let _e327 = select(_e323, -(_e320), (_e318 >= vec4(0f)));
    r0_.x = _e327.x;
    r0_.y = _e327.y;
    r0_.z = _e327.z;
    let _e337 = c[8];
    r1_.x = abs(_e337.yyyy).x;
    let _e344 = r0_;
    let _e348 = c[8];
    r0_.w = (_e344.wwww + -(_e348.xxxx)).w;
    let _e356 = r0_;
    r1_.y = select(-(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz), -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy), (_e356.wwww >= vec4(0f))).y;
    let _e381 = c[8];
    r1_.z = vec4((1f / _e381.yyyy.w)).z;
    let _e391 = r0_;
    let _e394 = r1_;
    r0_.w = saturate((_e391.wwww * _e394.zzzz)).w;
    let _e402 = r1_;
    let _e406 = r1_;
    let _e409 = r0_;
    r0_.w = select(_e409.wwww, _e406.yyyy, (-(_e402.xxxx) >= vec4(0f))).w;
    let _e419 = v5_;
    let _e424 = textureSample(t2_, s2_, _e419.xy);
    r1_ = _e424;
    let _e427 = r1_;
    let _e435 = (_e427.wyzw + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).xxxx);
    r1_.x = _e435.x;
    r1_.y = _e435.y;
    let _e442 = v5_;
    let _e447 = textureSample(t3_, s3_, _e442.xy);
    r2_ = _e447;
    let _e450 = r2_;
    let _e458 = (_e450.xywy + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).xxxx);
    r1_.z = _e458.z;
    r1_.w = _e458.w;
    let _e465 = r1_;
    let _e467 = r1_;
    let _e468 = (_e465 + _e467);
    r1_.z = _e468.z;
    r1_.w = _e468.w;
    let _e475 = r1_;
    let _e483 = r1_;
    let _e487 = ((_e475 * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).yyyy) + -(_e483.zwzw));
    r1_.x = _e487.x;
    r1_.y = _e487.y;
    let _e494 = r0_;
    let _e497 = r1_;
    let _e499 = r1_;
    let _e502 = ((_e494.wwww * _e497) + _e499.zwzw);
    r1_.x = _e502.x;
    r1_.y = _e502.y;
    let _e509 = r1_;
    let _e512 = r1_;
    r0_.w = ((_e509.xxxx * -(_e512.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy)).w;
    let _e528 = r1_;
    let _e531 = r1_;
    let _e535 = r0_;
    r0_.w = ((_e528.yyyy * -(_e531.yyyy)) + _e535.wwww).w;
    let _e543 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e543.wwww.w))).w;
    let _e553 = r0_;
    r0_.w = vec4((1f / _e553.wwww.w)).w;
    let _e563 = r1_;
    let _e566 = v4_;
    let _e568 = (_e563.yyyy * _e566.xxyz);
    r1_.y = _e568.y;
    r1_.z = _e568.z;
    r1_.w = _e568.w;
    let _e577 = v3_;
    let _e579 = r1_;
    let _e582 = r1_;
    let _e585 = ((_e577 * _e579.xxxx) + _e582.yzww);
    r1_.x = _e585.x;
    r1_.y = _e585.y;
    r1_.z = _e585.z;
    let _e594 = r0_;
    let _e596 = r0_;
    let _e599 = r1_;
    let _e601 = ((_e594 * _e596.wwww) + _e599);
    r0_.x = _e601.x;
    r0_.y = _e601.y;
    r0_.z = _e601.z;
    let _e610 = r0_;
    let _e617 = _e610.xyz;
    let _e621 = (_e610 * vec4(inverseSqrt(dot(_e617, _e617))));
    r1_.x = _e621.x;
    r1_.y = _e621.y;
    r1_.z = _e621.z;
    let _e630 = r1_;
    let _e634 = c[2];
    let _e635 = (_e630.yyyy * _e634);
    r0_.x = _e635.x;
    r0_.y = _e635.y;
    r0_.z = _e635.z;
    let _e644 = r1_;
    let _e648 = c[1];
    let _e650 = r0_;
    let _e652 = ((_e644.xxxx * _e648) + _e650);
    r0_.x = _e652.x;
    r0_.y = _e652.y;
    r0_.z = _e652.z;
    let _e661 = r1_;
    let _e665 = c[3];
    let _e667 = r0_;
    let _e669 = ((_e661.zzzz * _e665) + _e667);
    r0_.x = _e669.x;
    r0_.y = _e669.y;
    r0_.z = _e669.z;
    let _e678 = r0_;
    r0_.z = ((_e678.zzzz * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).zzzz) + vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).zzzz).z;
    let _e698 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e698.zzzz.w))).z;
    let _e708 = r0_;
    let _e710 = r0_;
    let _e719 = ((_e708 * _e710.zzzz) + vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww);
    oC0_.x = _e719.x;
    oC0_.y = _e719.y;
    let _e727 = c[9];
    r0_.x = vec4(log2(abs(_e727.wwww.w))).x;
    let _e737 = r0_;
    oC0_.z = saturate((_e737.xxxx * vec4<f32>(-0.49803922f, 2f, 8f, 0.0866434f).wwww)).z;
    let _e752 = c[14];
    r0_.x = _e752.xxxx.x;
    let _e758 = r0_;
    oC0_.w = (_e758.xxxx + vec4<f32>(0.5019608f, 0f, 0f, 0f).xxxx).w;
    let _e771 = oC0_;
    return Output(_e771);
}
