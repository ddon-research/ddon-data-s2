struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e7 = v0_;
    r0_.z = (_e4.xxxx + _e7.xxxx).z;
    let _e14 = v0_;
    let _e15 = _e14.yyyy;
    r0_.y = _e15.y;
    r0_.w = _e15.w;
    let _e22 = r0_;
    let _e23 = _e22.zwzw;
    let _e28 = textureSample(t0_, s0_, _e23.xy);
    r1_ = _e28;
    let _e31 = r1_;
    let _e35 = c[7];
    let _e37 = (_e31.xyxy * _e35.xxxx);
    r0_.z = _e37.z;
    r0_.w = _e37.w;
    let _e45 = c[1];
    let _e48 = v0_;
    r0_.x = (_e45.xxxx + _e48.xxxx).x;
    let _e55 = r0_;
    let _e60 = textureSample(t0_, s0_, _e55.xy);
    r1_ = _e60;
    let _e63 = r1_;
    let _e66 = c[6];
    let _e69 = r0_;
    let _e72 = ((_e63 * _e66.xxxx) + _e69.zwzw);
    r0_.x = _e72.x;
    r0_.y = _e72.y;
    let _e80 = c[3];
    let _e83 = v0_;
    r1_.x = (_e80.xxxx + _e83.xxxx).x;
    let _e90 = v0_;
    let _e91 = _e90.yyyy;
    r1_.y = _e91.y;
    r1_.w = _e91.w;
    let _e98 = r1_;
    let _e103 = textureSample(t0_, s0_, _e98.xy);
    r2_ = _e103;
    let _e106 = r2_;
    let _e109 = c[8];
    let _e112 = r0_;
    let _e114 = ((_e106 * _e109.xxxx) + _e112);
    r0_.x = _e114.x;
    r0_.y = _e114.y;
    let _e122 = c[4];
    let _e125 = v0_;
    r1_.z = (_e122.xxxx + _e125.xxxx).z;
    let _e132 = r1_;
    let _e133 = _e132.zwzw;
    let _e138 = textureSample(t0_, s0_, _e133.xy);
    r1_ = _e138;
    let _e141 = r1_;
    let _e144 = c[9];
    let _e147 = r0_;
    let _e149 = ((_e141 * _e144.xxxx) + _e147);
    r0_.x = _e149.x;
    r0_.y = _e149.y;
    let _e157 = c[5];
    let _e160 = v0_;
    r1_.x = (_e157.xxxx + _e160.xxxx).x;
    let _e167 = v0_;
    r1_.y = _e167.yyyy.y;
    let _e173 = r1_;
    let _e178 = textureSample(t0_, s0_, _e173.xy);
    r1_ = _e178;
    let _e181 = r1_;
    let _e184 = c[10];
    let _e187 = r0_;
    let _e189 = ((_e181 * _e184.xxxx) + _e187);
    oC0_.x = _e189.x;
    oC0_.y = _e189.y;
    let _e200 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e200.z;
    oC0_.w = _e200.w;
    let _e207 = oC0_;
    return Output(_e207);
}
