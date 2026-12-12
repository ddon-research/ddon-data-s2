struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_cube<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_.x = _e3.x;
    r0_.y = _e3.y;
    r0_.z = _e3.z;
    let _e13 = c[1];
    r0_.w = _e13.yyyy.w;
    let _e19 = r0_;
    let _e24 = textureSampleLevel(t0_, s0_, _e19.xyz, _e19.w);
    r0_ = _e24;
    let _e27 = r0_;
    let _e29 = r0_;
    let _e30 = (_e27 * _e29);
    r1_.x = _e30.x;
    r1_.y = _e30.y;
    r1_.z = _e30.z;
    let _e39 = r0_;
    let _e41 = r0_;
    let _e50 = ((_e39 * -(_e41)) + vec4<f32>(1f, -1f, 0.01f, 0f).xxxx);
    r0_.x = _e50.x;
    r0_.y = _e50.y;
    r0_.z = _e50.z;
    let _e60 = c[1];
    let _e63 = r0_;
    let _e65 = r1_;
    let _e67 = ((_e60.zzzz * _e63) + _e65);
    r0_.x = _e67.x;
    r0_.y = _e67.y;
    r0_.z = _e67.z;
    let _e76 = r0_;
    let _e79 = c[3];
    let _e80 = (_e76 * _e79);
    r0_.x = _e80.x;
    r0_.y = _e80.y;
    r0_.z = _e80.z;
    let _e92 = vec4<f32>(1f, -1f, 0.01f, 0f);
    r1_.x = _e92.x;
    r1_.y = _e92.y;
    let _e99 = r1_;
    let _e103 = c[2];
    let _e105 = (_e99.yyyy + _e103.xxyz);
    r1_.y = _e105.y;
    r1_.z = _e105.z;
    r1_.w = _e105.w;
    let _e115 = c[2];
    let _e118 = r1_;
    let _e121 = r1_;
    let _e124 = ((_e115.wwww * _e118.yzww) + _e121.xxxx);
    r1_.x = _e124.x;
    r1_.y = _e124.y;
    r1_.z = _e124.z;
    let _e133 = r0_;
    let _e135 = r1_;
    let _e136 = (_e133 * _e135);
    r0_.x = _e136.x;
    r0_.y = _e136.y;
    r0_.z = _e136.z;
    let _e145 = r0_;
    let _e148 = r0_;
    r1_.x = max(_e145.xxxx, _e148.yyyy).x;
    let _e155 = r1_;
    let _e158 = r0_;
    r2_.x = max(_e155.xxxx, _e158.zzzz).x;
    let _e165 = r2_;
    r0_.w = (_e165.xxxx + vec4<f32>(1f, -1f, 0.01f, 0f).yyyy).w;
    let _e178 = r2_;
    r1_.x = vec4((1f / _e178.xxxx.w)).x;
    let _e188 = r0_;
    let _e191 = r1_;
    r0_.w = select(vec4<f32>(1f, -1f, 0.01f, 0f).xxxx, _e191.xxxx, (_e188.wwww >= vec4(0f))).w;
    let _e207 = r0_;
    r1_.x = max(_e207.wwww, vec4<f32>(1f, -1f, 0.01f, 0f).zzzz).x;
    let _e220 = r0_;
    let _e222 = r1_;
    let _e224 = (_e220 * _e222.xxxx);
    oC0_.x = _e224.x;
    oC0_.y = _e224.y;
    oC0_.z = _e224.z;
    let _e233 = r1_;
    oC0_.w = _e233.xxxx.w;
    let _e239 = oC0_;
    return Output(_e239);
}
