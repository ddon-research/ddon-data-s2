struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e8 = v1_;
    let _e9 = (_e6 + _e8);
    r0_.x = _e9.x;
    r0_.y = _e9.y;
    let _e16 = v1_;
    let _e18 = r0_;
    let _e21 = c[2];
    let _e25 = select(_e21, _e18, (_e16 >= vec4(0f)));
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e33 = c[2];
    let _e36 = r0_;
    let _e37 = min(_e33.zwzw, _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    let _e44 = r1_;
    let _e49 = textureSample(t0_, s0_, _e44.xy);
    r0_ = _e49;
    let _e52 = r0_;
    let _e54 = r0_;
    let _e55 = (_e52 * _e54);
    r0_.x = _e55.x;
    r0_.y = _e55.y;
    r0_.z = _e55.z;
    let _e64 = r0_;
    let _e66 = v0_;
    r0_ = (_e64 * _e66);
    let _e71 = c[3];
    r1_ = _e71;
    let _e74 = r0_;
    let _e76 = r1_;
    let _e79 = c[4];
    r0_ = ((_e74 * _e76) + _e79);
    let _e84 = v1_;
    let _e85 = _e84.zwzw;
    let _e90 = textureSample(t1_, s1_, _e85.xy);
    r1_ = _e90;
    let _e93 = r0_;
    let _e96 = r1_;
    r1_.y = (_e93.wwww * _e96.xxxx).y;
    let _e103 = r0_;
    let _e106 = r1_;
    let _e111 = c[1];
    r0_.w = ((_e103.wwww * -(_e106.xxxx)) + _e111.xxxx).w;
    let _e119 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e119.wwww >= vec4(0f)));
    let _e139 = r2_;
    if ((((_e139.x < 0f) || (_e139.y < 0f)) || (_e139.z < 0f)) || (_e139.w < 0f)) {
        discard;
    }
    let _e153 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e153.xxxx.w))).x;
    let _e163 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e163.yyyy.w))).y;
    let _e173 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e173.zzzz.w))).z;
    let _e183 = r0_;
    oC0_.x = vec4((1f / _e183.xxxx.w)).x;
    let _e193 = r0_;
    oC0_.y = vec4((1f / _e193.yyyy.w)).y;
    let _e203 = r0_;
    oC0_.z = vec4((1f / _e203.zzzz.w)).z;
    let _e213 = r1_;
    oC0_.w = _e213.yyyy.w;
    let _e219 = oC0_;
    return Output(_e219);
}
