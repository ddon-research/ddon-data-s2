struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    let _e28 = (_e25 * _e27);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    r0_.z = _e28.z;
    let _e37 = v0_;
    let _e40 = r0_;
    let _e44 = c[3];
    r0_.w = ((_e37.wwww * _e40.wwww) + -(_e44.xxxx)).w;
    let _e54 = c[3];
    let _e59 = c[3];
    r1_.x = (-(_e54.xxxx) + _e59.yyyy).x;
    let _e66 = r1_;
    r1_.x = vec4((1f / _e66.xxxx.w)).x;
    let _e76 = r0_;
    let _e79 = r1_;
    r0_.w = saturate((_e76.wwww * _e79.xxxx)).w;
    let _e87 = r0_;
    let _e91 = c[3];
    r0_.w = (_e87.wwww * _e91.zzzz).w;
    let _e98 = r0_;
    r0_.w = (_e98.wwww * vec4<f32>(-5.77078f, 1f, -1f, -0f).xxxx).w;
    let _e111 = r0_;
    r0_.w = vec4(exp2(_e111.wwww.w)).w;
    let _e120 = r0_;
    r0_.w = (-(_e120.wwww) + vec4<f32>(-5.77078f, 1f, -1f, -0f).yyyy).w;
    let _e134 = r0_;
    let _e139 = c[2];
    r1_.x = (-(_e134.wwww) + _e139.xxxx).x;
    let _e146 = r1_;
    r1_ = select(vec4<f32>(-5.77078f, 1f, -1f, -0f).wwww, vec4<f32>(-5.77078f, 1f, -1f, -0f).zzzz, (_e146.xxxx >= vec4(0f)));
    let _e166 = r1_;
    if ((((_e166.x < 0f) || (_e166.y < 0f)) || (_e166.z < 0f)) || (_e166.w < 0f)) {
        discard;
    }
    let _e180 = r0_;
    let _e183 = r0_;
    let _e184 = (_e180.wwww * _e183);
    r0_.x = _e184.x;
    r0_.y = _e184.y;
    r0_.z = _e184.z;
    let _e193 = r0_;
    let _e196 = c[1];
    let _e198 = (_e193 * _e196.xxxx);
    r0_.x = _e198.x;
    r0_.y = _e198.y;
    r0_.z = _e198.z;
    let _e207 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e207.xxxx.w))).x;
    let _e217 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e217.yyyy.w))).y;
    let _e227 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e227.zzzz.w))).z;
    let _e237 = r0_;
    oC0_.x = vec4((1f / _e237.xxxx.w)).x;
    let _e247 = r0_;
    oC0_.y = vec4((1f / _e247.yyyy.w)).y;
    let _e257 = r0_;
    oC0_.z = vec4((1f / _e257.zzzz.w)).z;
    let _e267 = r0_;
    oC0_.w = _e267.wwww.w;
    let _e273 = oC0_;
    return Output(_e273);
}
