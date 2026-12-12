struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[4];
    r0_.z = _e6.zzzz.z;
    let _e13 = c[7];
    r1_.z = _e13.z;
    r1_.w = _e13.w;
    let _e20 = r0_;
    let _e24 = r1_;
    let _e28 = c[8];
    let _e31 = ((-(_e20.zzzz) * _e24.zwzw) + _e28.zwzw);
    r0_.x = _e31.x;
    r0_.y = _e31.y;
    let _e38 = r0_;
    r0_.y = vec4((1f / _e38.yyyy.w)).y;
    let _e48 = r0_;
    let _e51 = r0_;
    r0_.x = (_e48.yyyy * _e51.xxxx).x;
    let _e58 = r0_;
    o0_.z = min(_e58.xxxx, vec4<f32>(1f, 2.2f, 0.5f, 0f).xxxx).z;
    let _e71 = v1_;
    r0_.x = vec4(log2(abs(_e71.xxxx.w))).x;
    let _e81 = v1_;
    r0_.y = vec4(log2(abs(_e81.yyyy.w))).y;
    let _e91 = v1_;
    r0_.z = vec4(log2(abs(_e91.zzzz.w))).z;
    let _e101 = r0_;
    let _e108 = (_e101 * vec4<f32>(1f, 2.2f, 0.5f, 0f).yyyy);
    r0_.x = _e108.x;
    r0_.y = _e108.y;
    r0_.z = _e108.z;
    let _e117 = r0_;
    o1_.x = vec4(exp2(_e117.xxxx.w)).x;
    let _e126 = r0_;
    o1_.y = vec4(exp2(_e126.yyyy.w)).y;
    let _e135 = r0_;
    o1_.z = vec4(exp2(_e135.zzzz.w)).z;
    let _e145 = c[2];
    let _e147 = v0_;
    let _e149 = (_e145 * _e147.yyyy);
    r0_.x = _e149.x;
    r0_.y = _e149.y;
    let _e156 = v0_;
    let _e160 = c[1];
    let _e162 = r0_;
    let _e164 = ((_e156.xxxx * _e160) + _e162);
    r0_.x = _e164.x;
    r0_.y = _e164.y;
    let _e171 = v0_;
    let _e175 = c[3];
    let _e177 = r0_;
    let _e179 = ((_e171.zzzz * _e175) + _e177);
    r0_.x = _e179.x;
    r0_.y = _e179.y;
    let _e186 = r0_;
    let _e189 = c[4];
    let _e190 = (_e186 + _e189);
    r0_.x = _e190.x;
    r0_.y = _e190.y;
    let _e197 = r0_;
    let _e200 = c[10];
    let _e203 = c[10];
    let _e206 = ((_e197 * _e200) + _e203.zwzw);
    r0_.x = _e206.x;
    r0_.y = _e206.y;
    let _e213 = r0_;
    let _e221 = (_e213.xyxy + vec4<f32>(1f, 2.2f, 0.5f, 0f).xxxx);
    r0_.z = _e221.z;
    r0_.w = _e221.w;
    let _e228 = r0_;
    let _e232 = c[11];
    r0_.z = (_e228.zzzz * _e232.zzzz).z;
    let _e239 = r0_;
    r0_.w = ((_e239.wwww * -(vec4<f32>(1f, 2.2f, 0.5f, 0f).zzzz)) + vec4<f32>(1f, 2.2f, 0.5f, 0f).xxxx).w;
    let _e260 = r0_;
    let _e264 = c[11];
    r1_.w = (_e260.wwww * _e264.wwww).w;
    let _e271 = r0_;
    r1_.z = (_e271.zzzz * vec4<f32>(1f, 2.2f, 0.5f, 0f).zzzz).z;
    let _e284 = r1_;
    let _e287 = c[11];
    let _e289 = (_e284 + _e287.xyxy);
    o2_.z = _e289.z;
    o2_.w = _e289.w;
    let _e296 = r0_;
    let _e300 = c[9];
    o0_.x = (_e296.xxxx + -(_e300.xxxx)).x;
    let _e308 = r0_;
    let _e312 = c[9];
    o0_.y = (_e308.yyyy + _e312.yyyy).y;
    o0_.w = vec4<f32>(1f, 2.2f, 0.5f, 0f).xxxx.w;
    let _e328 = v1_;
    o1_.w = _e328.wwww.w;
    let _e338 = vec4<f32>(1f, 2.2f, 0.5f, 0f).wwww;
    o2_.x = _e338.x;
    o2_.y = _e338.y;
    let _e345 = o0_;
    let _e347 = o1_;
    let _e349 = o2_;
    return Output(_e345, _e347, _e349);
}
