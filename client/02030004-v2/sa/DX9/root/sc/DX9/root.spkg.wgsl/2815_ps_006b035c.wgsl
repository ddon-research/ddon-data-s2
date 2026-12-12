struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v2_;
    let _e14 = textureSample(t0_, s0_, _e9.xy);
    r0_ = _e14;
    let _e17 = r0_;
    let _e20 = v3_;
    r0_.x = (_e17.yyyy * _e20.xxxx).x;
    let _e27 = r0_;
    let _e31 = c[1];
    oC0_.w = (_e27.xxxx * _e31.wwww).w;
    let _e38 = v0_;
    let _e43 = textureSample(t1_, s1_, _e38.xy);
    r0_ = _e43;
    let _e46 = r0_;
    let _e49 = c[2];
    let _e52 = (_e46 + -(_e49.xxxx));
    r0_.x = _e52.x;
    r0_.y = _e52.y;
    r0_.z = _e52.z;
    let _e61 = r0_;
    let _e68 = max(_e61, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r1_.x = _e68.x;
    r1_.y = _e68.y;
    r1_.z = _e68.z;
    let _e77 = v0_;
    let _e78 = _e77.zwzw;
    let _e83 = textureSample(t1_, s1_, _e78.xy);
    r0_ = _e83;
    let _e86 = r0_;
    let _e89 = c[2];
    let _e92 = (_e86 + -(_e89.xxxx));
    r0_.x = _e92.x;
    r0_.y = _e92.y;
    r0_.z = _e92.z;
    let _e101 = r0_;
    let _e108 = max(_e101, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e108.x;
    r2_.y = _e108.y;
    r2_.z = _e108.z;
    let _e117 = r1_;
    let _e119 = r2_;
    let _e120 = (_e117 + _e119);
    r0_.x = _e120.x;
    r0_.y = _e120.y;
    r0_.z = _e120.z;
    let _e129 = v1_;
    let _e134 = textureSample(t1_, s1_, _e129.xy);
    r1_ = _e134;
    let _e137 = r1_;
    let _e140 = c[2];
    let _e143 = (_e137 + -(_e140.xxxx));
    r1_.x = _e143.x;
    r1_.y = _e143.y;
    r1_.z = _e143.z;
    let _e152 = r1_;
    let _e159 = max(_e152, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e159.x;
    r2_.y = _e159.y;
    r2_.z = _e159.z;
    let _e168 = r0_;
    let _e170 = r2_;
    let _e171 = (_e168 + _e170);
    r0_.x = _e171.x;
    r0_.y = _e171.y;
    r0_.z = _e171.z;
    let _e180 = v1_;
    let _e181 = _e180.zwzw;
    let _e186 = textureSample(t1_, s1_, _e181.xy);
    r1_ = _e186;
    let _e189 = r1_;
    let _e192 = c[2];
    let _e195 = (_e189 + -(_e192.xxxx));
    r1_.x = _e195.x;
    r1_.y = _e195.y;
    r1_.z = _e195.z;
    let _e204 = r1_;
    let _e211 = max(_e204, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e211.x;
    r2_.y = _e211.y;
    r2_.z = _e211.z;
    let _e220 = r0_;
    let _e222 = r2_;
    let _e223 = (_e220 + _e222);
    r0_.x = _e223.x;
    r0_.y = _e223.y;
    r0_.z = _e223.z;
    let _e232 = r0_;
    let _e235 = c[1];
    let _e236 = (_e232 * _e235);
    r0_.x = _e236.x;
    r0_.y = _e236.y;
    r0_.z = _e236.z;
    let _e245 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e245.xxxx.w))).x;
    let _e255 = r0_;
    oC0_.x = vec4((1f / _e255.xxxx.w)).x;
    let _e265 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e265.yyyy.w))).x;
    let _e275 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e275.zzzz.w))).y;
    let _e285 = r0_;
    oC0_.z = vec4((1f / _e285.yyyy.w)).z;
    let _e295 = r0_;
    oC0_.y = vec4((1f / _e295.xxxx.w)).y;
    let _e305 = oC0_;
    return Output(_e305);
}
