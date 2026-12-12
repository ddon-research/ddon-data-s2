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
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
@group(1) @binding(8) 
var t4_: texture_2d<f32>;
@group(1) @binding(9) 
var s4_: sampler;
@group(1) @binding(10) 
var t5_: texture_2d<f32>;
@group(1) @binding(11) 
var s5_: sampler;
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
    let _e28 = vFace;
    let _e30 = v1_;
    let _e33 = v1_;
    let _e37 = select(_e33, -(_e30), (_e28 >= vec4(0f)));
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = v5_;
    let _e47 = _e46.zwzw;
    let _e52 = textureSample(t1_, s1_, _e47.xy);
    r1_ = _e52;
    let _e55 = r1_;
    let _e59 = c[8];
    let _e63 = c[8];
    let _e65 = ((_e55.yyyy * _e59.zwzw) + _e63);
    r1_.x = _e65.x;
    r1_.y = _e65.y;
    let _e72 = r1_;
    let _e74 = v5_;
    let _e75 = (_e72 + _e74);
    r1_.x = _e75.x;
    r1_.y = _e75.y;
    let _e82 = r1_;
    let _e87 = textureSample(t0_, s0_, _e82.xy);
    r2_ = _e87;
    let _e90 = r2_;
    let _e98 = (_e90.xywy + vec4<f32>(-0.49803922f, 2f, 1f, 0f).xxxx);
    r1_.z = _e98.z;
    r1_.w = _e98.w;
    let _e106 = c[7];
    let _e109 = v5_;
    let _e111 = (_e106.yyyy * _e109.zwzw);
    r2_.x = _e111.x;
    r2_.y = _e111.y;
    let _e118 = r2_;
    let _e123 = textureSample(t2_, s2_, _e118.xy);
    r2_ = _e123;
    let _e126 = r2_;
    let _e134 = (_e126.wyzw + vec4<f32>(-0.49803922f, 2f, 1f, 0f).xxxx);
    r2_.x = _e134.x;
    r2_.y = _e134.y;
    let _e141 = r2_;
    let _e144 = c[7];
    let _e146 = (_e141 * _e144.xxxx);
    r2_.x = _e146.x;
    r2_.y = _e146.y;
    let _e153 = r2_;
    let _e155 = r2_;
    let _e156 = (_e153 + _e155);
    r2_.x = _e156.x;
    r2_.y = _e156.y;
    let _e163 = r1_;
    let _e171 = r2_;
    let _e174 = ((_e163 * vec4<f32>(-0.49803922f, 2f, 1f, 0f).yyyy) + _e171.xyxy);
    r1_.z = _e174.z;
    r1_.w = _e174.w;
    let _e181 = r1_;
    let _e184 = r1_;
    r0_.w = ((_e181.zzzz * -(_e184.zzzz)) + vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz).w;
    let _e199 = r1_;
    let _e202 = r1_;
    let _e206 = r0_;
    r0_.w = ((_e199.wwww * -(_e202.wwww)) + _e206.wwww).w;
    let _e214 = r0_;
    r2_.x = max(_e214.wwww, vec4<f32>(-0.49803922f, 2f, 1f, 0f).wwww).x;
    let _e227 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e227.xxxx.w))).w;
    let _e237 = r0_;
    r0_.w = vec4((1f / _e237.wwww.w)).w;
    let _e247 = r1_;
    let _e250 = v4_;
    let _e251 = (_e247.wwww * _e250);
    r2_.x = _e251.x;
    r2_.y = _e251.y;
    r2_.z = _e251.z;
    let _e260 = v3_;
    let _e262 = r1_;
    let _e265 = r2_;
    let _e267 = ((_e260 * _e262.zzzz) + _e265);
    r2_.x = _e267.x;
    r2_.y = _e267.y;
    r2_.z = _e267.z;
    let _e276 = r0_;
    let _e278 = r0_;
    let _e281 = r2_;
    let _e283 = ((_e276 * _e278.wwww) + _e281);
    r0_.x = _e283.x;
    r0_.y = _e283.y;
    r0_.z = _e283.z;
    let _e292 = r0_;
    let _e299 = _e292.xyz;
    let _e303 = (_e292 * vec4(inverseSqrt(dot(_e299, _e299))));
    r2_.x = _e303.x;
    r2_.y = _e303.y;
    r2_.z = _e303.z;
    let _e312 = r2_;
    let _e316 = c[2];
    let _e317 = (_e312.yyyy * _e316);
    r0_.x = _e317.x;
    r0_.y = _e317.y;
    r0_.z = _e317.z;
    let _e326 = r2_;
    let _e330 = c[1];
    let _e332 = r0_;
    let _e334 = ((_e326.xxxx * _e330) + _e332);
    r0_.x = _e334.x;
    r0_.y = _e334.y;
    r0_.z = _e334.z;
    let _e343 = r2_;
    let _e347 = c[3];
    let _e349 = r0_;
    let _e351 = ((_e343.zzzz * _e347) + _e349);
    r0_.x = _e351.x;
    r0_.y = _e351.y;
    r0_.z = _e351.z;
    let _e360 = r0_;
    let _e362 = r0_;
    r0_.w = vec4(dot(_e360.xyz, _e362.xyz)).w;
    let _e371 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e371.wwww.w))).w;
    let _e381 = r0_;
    let _e384 = r0_;
    let _e386 = (_e381.wwww * _e384.xyxy);
    r1_.z = _e386.z;
    r1_.w = _e386.w;
    let _e393 = r1_;
    let _e408 = ((_e393.zwzw * vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx) + vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx);
    r2_.x = _e408.x;
    r2_.y = _e408.y;
    let _e415 = r2_;
    r2_.z = (-(_e415.yyyy) + vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz).z;
    let _e429 = r2_;
    let _e430 = _e429.xzzw;
    let _e435 = textureSample(t3_, s3_, _e430.xy);
    r2_ = _e435;
    let _e438 = r1_;
    let _e443 = textureSample(t4_, s4_, _e438.xy);
    r1_ = _e443;
    let _e446 = r1_;
    let _e450 = c[10];
    r1_ = (_e446.yyyy + -(_e450.wwww));
    let _e456 = r1_;
    if ((((_e456.x < 0f) || (_e456.y < 0f)) || (_e456.z < 0f)) || (_e456.w < 0f)) {
        discard;
    }
    let _e470 = r2_;
    let _e473 = v0_;
    r0_.w = (_e470.wwww * _e473.wwww).w;
    let _e481 = c[13];
    let _e484 = v2_;
    let _e485 = (_e481.yyyy * _e484);
    r1_.x = _e485.x;
    r1_.y = _e485.y;
    r1_.z = _e485.z;
    let _e495 = c[12];
    r2_.x = _e495.x;
    r2_.y = _e495.y;
    r2_.z = _e495.z;
    let _e504 = r2_;
    let _e507 = c[13];
    let _e510 = r1_;
    let _e512 = ((_e504 * _e507.xxxx) + _e510);
    r1_.x = _e512.x;
    r1_.y = _e512.y;
    r1_.z = _e512.z;
    let _e521 = r1_;
    let _e524 = c[12];
    let _e526 = (_e521 + -(_e524));
    r1_.x = _e526.x;
    r1_.y = _e526.y;
    r1_.z = _e526.z;
    let _e535 = r1_;
    let _e538 = c[11];
    r1_ = vec4(dot(_e535.xyz, _e538.xyz));
    let _e545 = r1_;
    if ((((_e545.x < 0f) || (_e545.y < 0f)) || (_e545.z < 0f)) || (_e545.w < 0f)) {
        discard;
    }
    r1_.y = vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).yyyy.y;
    let _e568 = r0_;
    let _e572 = c[6];
    let _e575 = r1_;
    r0_.w = saturate(((_e568.wwww * _e572.wwww) + _e575.yyyy)).w;
    let _e584 = r0_;
    let _e589 = c[4];
    r1_.x = (-(_e584.wwww) + _e589.xxxx).x;
    let _e596 = r1_;
    r1_ = select(-(vec4<f32>(-0.49803922f, 2f, 1f, 0f).wwww), -(vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz), (_e596.xxxx >= vec4(0f)));
    let _e618 = r1_;
    if ((((_e618.x < 0f) || (_e618.y < 0f)) || (_e618.z < 0f)) || (_e618.w < 0f)) {
        discard;
    }
    let _e638 = vPos;
    let _e639 = (vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx + _e638);
    r1_.x = _e639.x;
    r1_.y = _e639.y;
    let _e646 = r1_;
    let _e649 = c[14];
    let _e650 = (_e646 * _e649);
    r1_.x = _e650.x;
    r1_.y = _e650.y;
    let _e657 = r1_;
    let _e662 = textureSample(t5_, s5_, _e657.xy);
    r1_ = _e662;
    let _e665 = r0_;
    let _e669 = c[5];
    let _e672 = r1_;
    r0_.w = ((_e665.wwww * _e669.xxxx) + -(_e672.xxxx)).w;
    let _e681 = r0_;
    let _e685 = c[14];
    r0_.w = (_e681.wwww + -(_e685.zzzz)).w;
    let _e693 = r0_;
    r1_ = (_e693.wwww + vec4<f32>(-0.49803922f, 2f, 1f, 0f).zzzz);
    let _e704 = r1_;
    if ((((_e704.x < 0f) || (_e704.y < 0f)) || (_e704.z < 0f)) || (_e704.w < 0f)) {
        discard;
    }
    let _e718 = r0_;
    r0_.z = ((_e718.zzzz * vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).zzzz).z;
    let _e738 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e738.zzzz.w))).z;
    let _e748 = r0_;
    let _e750 = r0_;
    let _e759 = ((_e748 * _e750.zzzz) + vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).xxxx);
    oC0_.x = _e759.x;
    oC0_.y = _e759.y;
    let _e767 = c[9];
    r0_.x = vec4(log2(abs(_e767.wwww.w))).x;
    let _e777 = r0_;
    oC0_.z = saturate((_e777.xxxx * vec4<f32>(0.5f, -0.0019607844f, 8f, 0.0866434f).wwww)).z;
    let _e792 = c[15];
    r0_.x = _e792.xxxx.x;
    let _e798 = r0_;
    oC0_.w = (_e798.xxxx + vec4<f32>(0.5019608f, 0f, 0f, 0f).xxxx).w;
    let _e811 = oC0_;
    return Output(_e811);
}
