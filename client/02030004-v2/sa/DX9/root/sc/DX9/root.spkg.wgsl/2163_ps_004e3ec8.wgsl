struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v2_;
    let _e8 = _e7.zwzw;
    let _e13 = textureSample(t0_, s0_, _e8.xy);
    r0_ = _e13;
    let _e16 = r0_;
    let _e19 = v1_;
    let _e23 = c[1];
    r0_.x = ((_e16.wwww * _e19.wwww) + -(_e23.xxxx)).x;
    let _e32 = r0_;
    r0_ = select(vec4<f32>(-0f, -1f, -255f, -65025f).yyyy, vec4<f32>(-0f, -1f, -255f, -65025f).xxxx, (_e32.xxxx >= vec4(0f)));
    let _e52 = r0_;
    if ((((_e52.x < 0f) || (_e52.y < 0f)) || (_e52.z < 0f)) || (_e52.w < 0f)) {
        discard;
    }
    let _e66 = v0_;
    r0_.x = vec4((1f / _e66.yyyy.w)).x;
    let _e76 = r0_;
    let _e79 = v0_;
    r0_.x = (_e76.xxxx * _e79.xxxx).x;
    let _e86 = r0_;
    let _e95 = (_e86.xxxx * -(vec4<f32>(-0f, -1f, -255f, -65025f).yzww));
    r0_.x = _e95.x;
    r0_.y = _e95.y;
    r0_.z = _e95.z;
    let _e104 = r0_;
    let _e105 = fract(_e104);
    r0_.x = _e105.x;
    r0_.y = _e105.y;
    r0_.z = _e105.z;
    let _e114 = r0_;
    let _e124 = r0_;
    let _e126 = ((_e114.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e124);
    oC0_.x = _e126.x;
    oC0_.y = _e126.y;
    oC0_.z = _e126.z;
    let _e136 = c[1];
    oC0_.w = _e136.yyyy.w;
    let _e142 = oC0_;
    return Output(_e142);
}
