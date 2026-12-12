struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o7_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>, @location(4) in_v4_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    let _e11 = v1_;
    let _e25 = ((_e11 * vec4<f32>(2f, -1f, 1.001f, -0f).xxxx) + vec4<f32>(2f, -1f, 1.001f, -0f).yyyy);
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    r0_.z = _e25.z;
    let _e35 = c[5];
    let _e37 = r0_;
    r1_.x = vec4(dot(_e35.xyz, _e37.xyz)).x;
    let _e47 = c[6];
    let _e49 = r0_;
    r1_.y = vec4(dot(_e47.xyz, _e49.xyz)).y;
    let _e59 = c[7];
    let _e61 = r0_;
    r1_.z = vec4(dot(_e59.xyz, _e61.xyz)).z;
    let _e70 = r1_;
    let _e72 = r1_;
    r0_.x = vec4(dot(_e70.xyz, _e72.xyz)).x;
    let _e81 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e81.xxxx.w))).x;
    let _e91 = r0_;
    let _e94 = r1_;
    let _e95 = (_e91.xxxx * _e94);
    o3_.x = _e95.x;
    o3_.y = _e95.y;
    o3_.z = _e95.z;
    let _e110 = v3_;
    let _e112 = (vec4<f32>(2f, -1f, 1.001f, -0f).zzzz + -(_e110));
    r0_.x = _e112.x;
    r0_.y = _e112.y;
    r0_.z = _e112.z;
    let _e121 = r0_;
    r0_.x = vec4((1f / _e121.xxxx.w)).x;
    let _e131 = r0_;
    let _e134 = v3_;
    r0_.x = (_e131.xxxx * _e134.xxxx).x;
    let _e141 = r0_;
    r1_.x = vec4(log2(abs(_e141.xxxx.w))).x;
    let _e151 = r0_;
    r0_.x = vec4((1f / _e151.yyyy.w)).x;
    let _e161 = r0_;
    r0_.y = vec4((1f / _e161.zzzz.w)).y;
    let _e171 = r0_;
    let _e173 = v3_;
    let _e175 = (_e171 * _e173.yzzw);
    r0_.x = _e175.x;
    r0_.y = _e175.y;
    let _e182 = r0_;
    r1_.z = vec4(log2(abs(_e182.yyyy.w))).z;
    let _e192 = r0_;
    r1_.y = vec4(log2(abs(_e192.xxxx.w))).y;
    let _e202 = r1_;
    let _e209 = (_e202 * vec4<f32>(2.2f, 0f, 0f, 0f).xxxx);
    r0_.x = _e209.x;
    r0_.y = _e209.y;
    r0_.z = _e209.z;
    let _e218 = r0_;
    o2_.x = vec4(exp2(_e218.xxxx.w)).x;
    let _e227 = r0_;
    o2_.y = vec4(exp2(_e227.yyyy.w)).y;
    let _e236 = r0_;
    o2_.z = vec4(exp2(_e236.zzzz.w)).z;
    let _e245 = v0_;
    r0_ = ((_e245.xyzx * -(vec4<f32>(2f, -1f, 1.001f, -0f).yyyw)) + -(vec4<f32>(2f, -1f, 1.001f, -0f).wwwy));
    let _e266 = c[6];
    let _e268 = r0_;
    r1_.y = vec4(dot(_e266, _e268)).y;
    let _e275 = r1_;
    let _e279 = c[2];
    r2_ = (_e275.yyyy * _e279);
    let _e284 = c[5];
    let _e286 = r0_;
    r1_.x = vec4(dot(_e284, _e286)).x;
    let _e294 = c[7];
    let _e296 = r0_;
    r1_.z = vec4(dot(_e294, _e296)).z;
    let _e303 = r1_;
    let _e307 = c[1];
    let _e309 = r2_;
    r0_ = ((_e303.xxxx * _e307) + _e309);
    let _e314 = r1_;
    o4_.x = _e314.x;
    o4_.y = _e314.y;
    o4_.z = _e314.z;
    let _e323 = r1_;
    let _e327 = c[3];
    let _e329 = r0_;
    r0_ = ((_e323.zzzz * _e327) + _e329);
    let _e334 = r0_;
    let _e337 = c[4];
    r0_ = (_e334 + _e337);
    let _e342 = c[8];
    let _e345 = r0_;
    let _e349 = r0_;
    o0_.x = ((_e342.xxxx * -(_e345.wwww)) + _e349.xxxx).x;
    let _e358 = c[8];
    let _e361 = r0_;
    let _e364 = r0_;
    o0_.y = ((_e358.yyyy * _e361.wwww) + _e364.yyyy).y;
    let _e372 = r0_;
    o0_.z = _e372.z;
    o0_.w = _e372.w;
    let _e379 = r0_;
    let _e380 = _e379.zwzw;
    o1_.x = _e380.x;
    o1_.y = _e380.y;
    let _e387 = v3_;
    o2_.w = _e387.wwww.w;
    let _e393 = v1_;
    o3_.w = _e393.wwww.w;
    o4_.w = -(vec4<f32>(2f, -1f, 1.001f, -0f).wwww).w;
    o5_ = -(vec4<f32>(2f, -1f, 1.001f, -0f).wyww);
    o6_ = -(vec4<f32>(2f, -1f, 1.001f, -0f).ywww);
    let _e425 = v2_;
    o7_.x = _e425.x;
    o7_.y = _e425.y;
    let _e432 = v4_;
    let _e433 = _e432.xyxy;
    o7_.z = _e433.z;
    o7_.w = _e433.w;
    let _e440 = o0_;
    let _e442 = o1_;
    let _e444 = o2_;
    let _e446 = o3_;
    let _e448 = o4_;
    let _e450 = o5_;
    let _e452 = o6_;
    let _e454 = o7_;
    return Output(_e440, _e442, _e444, _e446, _e448, _e450, _e452, _e454);
}
