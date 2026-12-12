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
    let _e20 = r0_;
    r0_.x = (_e17.yyyy * _e20.yyyy).x;
    let _e27 = r0_;
    let _e30 = v3_;
    r0_.x = (_e27.xxxx * _e30.xxxx).x;
    let _e37 = r0_;
    let _e41 = c[1];
    oC0_.w = (_e37.xxxx * _e41.wwww).w;
    let _e48 = v0_;
    let _e53 = textureSample(t1_, s1_, _e48.xy);
    r0_ = _e53;
    let _e56 = r0_;
    let _e59 = c[2];
    let _e62 = (_e56 + -(_e59.xxxx));
    r0_.x = _e62.x;
    r0_.y = _e62.y;
    r0_.z = _e62.z;
    let _e71 = r0_;
    let _e78 = max(_e71, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r1_.x = _e78.x;
    r1_.y = _e78.y;
    r1_.z = _e78.z;
    let _e87 = v0_;
    let _e88 = _e87.zwzw;
    let _e93 = textureSample(t1_, s1_, _e88.xy);
    r0_ = _e93;
    let _e96 = r0_;
    let _e99 = c[2];
    let _e102 = (_e96 + -(_e99.xxxx));
    r0_.x = _e102.x;
    r0_.y = _e102.y;
    r0_.z = _e102.z;
    let _e111 = r0_;
    let _e118 = max(_e111, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e118.x;
    r2_.y = _e118.y;
    r2_.z = _e118.z;
    let _e127 = r1_;
    let _e129 = r2_;
    let _e130 = (_e127 + _e129);
    r0_.x = _e130.x;
    r0_.y = _e130.y;
    r0_.z = _e130.z;
    let _e139 = v1_;
    let _e144 = textureSample(t1_, s1_, _e139.xy);
    r1_ = _e144;
    let _e147 = r1_;
    let _e150 = c[2];
    let _e153 = (_e147 + -(_e150.xxxx));
    r1_.x = _e153.x;
    r1_.y = _e153.y;
    r1_.z = _e153.z;
    let _e162 = r1_;
    let _e169 = max(_e162, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e169.x;
    r2_.y = _e169.y;
    r2_.z = _e169.z;
    let _e178 = r0_;
    let _e180 = r2_;
    let _e181 = (_e178 + _e180);
    r0_.x = _e181.x;
    r0_.y = _e181.y;
    r0_.z = _e181.z;
    let _e190 = v1_;
    let _e191 = _e190.zwzw;
    let _e196 = textureSample(t1_, s1_, _e191.xy);
    r1_ = _e196;
    let _e199 = r1_;
    let _e202 = c[2];
    let _e205 = (_e199 + -(_e202.xxxx));
    r1_.x = _e205.x;
    r1_.y = _e205.y;
    r1_.z = _e205.z;
    let _e214 = r1_;
    let _e221 = max(_e214, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e221.x;
    r2_.y = _e221.y;
    r2_.z = _e221.z;
    let _e230 = r0_;
    let _e232 = r2_;
    let _e233 = (_e230 + _e232);
    r0_.x = _e233.x;
    r0_.y = _e233.y;
    r0_.z = _e233.z;
    let _e242 = r0_;
    let _e245 = c[1];
    let _e246 = (_e242 * _e245);
    r0_.x = _e246.x;
    r0_.y = _e246.y;
    r0_.z = _e246.z;
    let _e255 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e255.xxxx.w))).x;
    let _e265 = r0_;
    oC0_.x = vec4((1f / _e265.xxxx.w)).x;
    let _e275 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e275.yyyy.w))).x;
    let _e285 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e285.zzzz.w))).y;
    let _e295 = r0_;
    oC0_.z = vec4((1f / _e295.yyyy.w)).z;
    let _e305 = r0_;
    oC0_.y = vec4((1f / _e305.xxxx.w)).y;
    let _e315 = oC0_;
    return Output(_e315);
}
