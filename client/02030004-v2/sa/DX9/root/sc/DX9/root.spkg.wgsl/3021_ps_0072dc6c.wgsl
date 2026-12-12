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
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e27 = vPos;
    let _e28 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e27);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    let _e35 = r0_;
    let _e38 = c[6];
    let _e40 = (_e35 * _e38.zwzw);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    let _e47 = v5_;
    let _e52 = textureSample(t0_, s0_, _e47.xy);
    r1_ = _e52;
    let _e55 = r1_;
    let _e57 = r1_;
    let _e58 = (_e55 * _e57);
    r1_.x = _e58.x;
    r1_.y = _e58.y;
    r1_.z = _e58.z;
    let _e67 = r1_;
    let _e69 = v0_;
    r1_ = (_e67 * _e69);
    let _e73 = r0_;
    let _e78 = textureSample(t1_, s1_, _e73.xy);
    r0_ = _e78;
    let _e81 = r0_;
    r0_.x = vec4(dot(_e81.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e96 = r0_;
    let _e100 = c[3];
    r0_.x = (_e96.xxxx + _e100.zzzz).x;
    let _e107 = r0_;
    r0_.x = vec4((1f / _e107.xxxx.w)).x;
    let _e118 = c[4];
    let _e121 = r0_;
    let _e124 = v4_;
    r0_.x = ((_e118.zzzz * _e121.xxxx) + -(_e124.zzzz)).x;
    let _e133 = r0_;
    let _e137 = v3_;
    r0_.x = (abs(_e133.xxxx) * _e137.wwww).x;
    let _e144 = r0_;
    r2_.x = min(_e144.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e157 = r1_;
    let _e160 = r2_;
    r0_.x = (_e157.wwww * _e160.xxxx).x;
    let _e168 = c[8];
    let _e170 = r1_;
    r0_.y = vec4(dot(_e168.xyz, _e170.xyz)).y;
    let _e179 = r0_;
    let _e183 = c[9];
    r0_.y = (_e179.yyyy + -(_e183.xxxx)).y;
    let _e192 = c[9];
    let _e197 = c[9];
    r0_.z = (-(_e192.xxxx) + _e197.yyyy).z;
    let _e204 = r0_;
    r0_.z = vec4((1f / _e204.zzzz.w)).z;
    let _e214 = r0_;
    let _e217 = r0_;
    r0_.y = saturate((_e214.zzzz * _e217.yyyy)).y;
    let _e225 = r0_;
    let _e229 = c[9];
    r0_.y = (_e225.yyyy * _e229.zzzz).y;
    let _e236 = r0_;
    r0_.y = (_e236.yyyy * vec4<f32>(-5.77078f, -1f, -0f, 0f).xxxx).y;
    let _e249 = r0_;
    r0_.y = vec4(exp2(_e249.yyyy.w)).y;
    let _e258 = r0_;
    r0_.y = (-(_e258.yyyy) + vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).y;
    let _e272 = r0_;
    let _e275 = r0_;
    r0_.z = (_e272.yyyy * _e275.xxxx).z;
    let _e282 = r0_;
    let _e285 = r0_;
    let _e290 = c[7];
    r0_.x = ((_e282.xxxx * -(_e285.yyyy)) + _e290.xxxx).x;
    let _e298 = r0_;
    r2_ = select(vec4<f32>(-5.77078f, -1f, -0f, 0f).zzzz, vec4<f32>(-5.77078f, -1f, -0f, 0f).yyyy, (_e298.xxxx >= vec4(0f)));
    let _e318 = r2_;
    if ((((_e318.x < 0f) || (_e318.y < 0f)) || (_e318.z < 0f)) || (_e318.w < 0f)) {
        discard;
    }
    let _e332 = v2_;
    let _e340 = min(_e332.xyzz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.x = _e340.x;
    r0_.y = _e340.y;
    r0_.w = _e340.w;
    let _e349 = r1_;
    let _e352 = r0_;
    let _e354 = v1_;
    let _e357 = ((_e349.xyzz * _e352) + _e354.xyzz);
    r0_.x = _e357.x;
    r0_.y = _e357.y;
    r0_.w = _e357.w;
    let _e366 = r0_;
    let _e369 = c[5];
    let _e371 = (_e366 * _e369.xxxx);
    r0_.x = _e371.x;
    r0_.y = _e371.y;
    r0_.w = _e371.w;
    let _e380 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e380.xxxx.w))).x;
    let _e390 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e390.yyyy.w))).y;
    let _e400 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e400.wwww.w))).w;
    let _e410 = r0_;
    oC0_.x = vec4((1f / _e410.xxxx.w)).x;
    let _e420 = r0_;
    oC0_.y = vec4((1f / _e420.yyyy.w)).y;
    let _e430 = r0_;
    oC0_.z = vec4((1f / _e430.wwww.w)).z;
    let _e440 = r0_;
    oC0_.w = _e440.zzzz.w;
    let _e446 = oC0_;
    return Output(_e446);
}
