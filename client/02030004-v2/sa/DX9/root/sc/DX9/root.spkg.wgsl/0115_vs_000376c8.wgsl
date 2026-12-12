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
var<private> o2_: vec4<f32>;
var<private> o1_: vec4<f32>;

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
    o0_.z = min(_e58.xxxx, vec4<f32>(1f, 2.2f, 0f, 0f).xxxx).z;
    let _e72 = c[11];
    let _e74 = v1_;
    let _e75 = (_e72 * _e74);
    o2_.x = _e75.x;
    o2_.y = _e75.y;
    let _e83 = c[12];
    r0_.x = vec4(log2(abs(_e83.xxxx.w))).x;
    let _e94 = c[12];
    r0_.y = vec4(log2(abs(_e94.yyyy.w))).y;
    let _e105 = c[12];
    r0_.z = vec4(log2(abs(_e105.zzzz.w))).z;
    let _e115 = r0_;
    let _e122 = (_e115 * vec4<f32>(1f, 2.2f, 0f, 0f).yyyy);
    r0_.x = _e122.x;
    r0_.y = _e122.y;
    r0_.z = _e122.z;
    let _e131 = r0_;
    o1_.x = vec4(exp2(_e131.xxxx.w)).x;
    let _e140 = r0_;
    o1_.y = vec4(exp2(_e140.yyyy.w)).y;
    let _e149 = r0_;
    o1_.z = vec4(exp2(_e149.zzzz.w)).z;
    let _e159 = c[2];
    let _e161 = v0_;
    let _e163 = (_e159 * _e161.yyyy);
    r0_.x = _e163.x;
    r0_.y = _e163.y;
    let _e170 = v0_;
    let _e174 = c[1];
    let _e176 = r0_;
    let _e178 = ((_e170.xxxx * _e174) + _e176);
    r0_.x = _e178.x;
    r0_.y = _e178.y;
    let _e185 = v0_;
    let _e189 = c[3];
    let _e191 = r0_;
    let _e193 = ((_e185.zzzz * _e189) + _e191);
    r0_.x = _e193.x;
    r0_.y = _e193.y;
    let _e200 = r0_;
    let _e203 = c[4];
    let _e204 = (_e200 + _e203);
    r0_.x = _e204.x;
    r0_.y = _e204.y;
    let _e211 = r0_;
    let _e214 = c[10];
    let _e217 = c[10];
    let _e220 = ((_e211 * _e214) + _e217.zwzw);
    r0_.x = _e220.x;
    r0_.y = _e220.y;
    let _e227 = r0_;
    let _e231 = c[9];
    o0_.x = (_e227.xxxx + -(_e231.xxxx)).x;
    let _e239 = r0_;
    let _e243 = c[9];
    o0_.y = (_e239.yyyy + _e243.yyyy).y;
    o0_.w = vec4<f32>(1f, 2.2f, 0f, 0f).xxxx.w;
    let _e260 = c[12];
    o1_.w = _e260.wwww.w;
    let _e270 = vec4<f32>(1f, 2.2f, 0f, 0f).zzzz;
    o2_.z = _e270.z;
    o2_.w = _e270.w;
    let _e277 = o0_;
    let _e279 = o1_;
    let _e281 = o2_;
    return Output(_e277, _e279, _e281);
}
