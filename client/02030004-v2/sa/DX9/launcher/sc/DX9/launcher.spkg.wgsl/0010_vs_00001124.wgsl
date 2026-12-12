struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e8 = c[4];
    r0_.z = _e8.zzzz.z;
    let _e15 = c[7];
    r1_.z = _e15.z;
    r1_.w = _e15.w;
    let _e22 = r0_;
    let _e26 = r1_;
    let _e30 = c[8];
    let _e33 = ((-(_e22.zzzz) * _e26.zwzw) + _e30.zwzw);
    r0_.x = _e33.x;
    r0_.y = _e33.y;
    let _e40 = r0_;
    r0_.y = vec4((1f / _e40.yyyy.w)).y;
    let _e50 = r0_;
    let _e53 = r0_;
    r0_.x = (_e50.yyyy * _e53.xxxx).x;
    let _e60 = r0_;
    o0_.z = min(_e60.xxxx, vec4<f32>(1f, 2.2f, 0f, 0f).xxxx).z;
    let _e74 = c[11];
    let _e76 = v2_;
    let _e77 = (_e74 * _e76);
    o2_.x = _e77.x;
    o2_.y = _e77.y;
    let _e84 = v1_;
    r0_.x = vec4(log2(abs(_e84.xxxx.w))).x;
    let _e94 = v1_;
    r0_.y = vec4(log2(abs(_e94.yyyy.w))).y;
    let _e104 = v1_;
    r0_.z = vec4(log2(abs(_e104.zzzz.w))).z;
    let _e114 = r0_;
    let _e121 = (_e114 * vec4<f32>(1f, 2.2f, 0f, 0f).yyyy);
    r0_.x = _e121.x;
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    let _e130 = r0_;
    o1_.x = vec4(exp2(_e130.xxxx.w)).x;
    let _e139 = r0_;
    o1_.y = vec4(exp2(_e139.yyyy.w)).y;
    let _e148 = r0_;
    o1_.z = vec4(exp2(_e148.zzzz.w)).z;
    let _e158 = c[2];
    let _e160 = v0_;
    let _e162 = (_e158 * _e160.yyyy);
    r0_.x = _e162.x;
    r0_.y = _e162.y;
    let _e169 = v0_;
    let _e173 = c[1];
    let _e175 = r0_;
    let _e177 = ((_e169.xxxx * _e173) + _e175);
    r0_.x = _e177.x;
    r0_.y = _e177.y;
    let _e184 = v0_;
    let _e188 = c[3];
    let _e190 = r0_;
    let _e192 = ((_e184.zzzz * _e188) + _e190);
    r0_.x = _e192.x;
    r0_.y = _e192.y;
    let _e199 = r0_;
    let _e202 = c[4];
    let _e203 = (_e199 + _e202);
    r0_.x = _e203.x;
    r0_.y = _e203.y;
    let _e210 = r0_;
    let _e213 = c[10];
    let _e216 = c[10];
    let _e219 = ((_e210 * _e213) + _e216.zwzw);
    r0_.x = _e219.x;
    r0_.y = _e219.y;
    let _e226 = r0_;
    let _e230 = c[9];
    o0_.x = (_e226.xxxx + -(_e230.xxxx)).x;
    let _e238 = r0_;
    let _e242 = c[9];
    o0_.y = (_e238.yyyy + _e242.yyyy).y;
    o0_.w = vec4<f32>(1f, 2.2f, 0f, 0f).xxxx.w;
    let _e258 = v1_;
    o1_.w = _e258.wwww.w;
    let _e268 = vec4<f32>(1f, 2.2f, 0f, 0f).zzzz;
    o2_.z = _e268.z;
    o2_.w = _e268.w;
    let _e275 = o0_;
    let _e277 = o1_;
    let _e279 = o2_;
    return Output(_e275, _e277, _e279);
}
