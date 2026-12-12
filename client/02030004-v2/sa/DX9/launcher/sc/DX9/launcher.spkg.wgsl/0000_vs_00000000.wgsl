struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    r0_.x = vec4(log2(abs(_e7.xxxx.w))).x;
    let _e17 = v1_;
    r0_.y = vec4(log2(abs(_e17.yyyy.w))).y;
    let _e27 = v1_;
    r0_.z = vec4(log2(abs(_e27.zzzz.w))).z;
    let _e37 = r0_;
    let _e44 = (_e37 * vec4<f32>(2.2f, 1f, 0f, 0f).xxxx);
    r0_.x = _e44.x;
    r0_.y = _e44.y;
    r0_.z = _e44.z;
    let _e53 = r0_;
    o1_.x = vec4(exp2(_e53.xxxx.w)).x;
    let _e62 = r0_;
    o1_.y = vec4(exp2(_e62.yyyy.w)).y;
    let _e71 = r0_;
    o1_.z = vec4(exp2(_e71.zzzz.w)).z;
    let _e80 = v0_;
    let _e82 = v0_;
    let _e89 = select(vec4(0f), vec4(1f), (_e80 < -(_e82)));
    r0_.x = _e89.x;
    r0_.y = _e89.y;
    let _e96 = v0_;
    let _e98 = fract(_e96.xyxy);
    r0_.z = _e98.z;
    r0_.w = _e98.w;
    let _e105 = r0_;
    let _e109 = v0_;
    let _e110 = (-(_e105.zwzw) + _e109);
    r1_.x = _e110.x;
    r1_.y = _e110.y;
    let _e117 = r0_;
    let _e120 = r0_;
    let _e126 = select(vec4(0f), vec4(1f), (-(_e117) < _e120));
    r0_.z = _e126.z;
    r0_.w = _e126.w;
    let _e133 = r0_;
    let _e135 = r0_;
    let _e138 = r1_;
    let _e140 = ((_e133 * _e135.zwzw) + _e138);
    r0_.x = _e140.x;
    r0_.y = _e140.y;
    let _e147 = r0_;
    let _e151 = c[2];
    r1_ = (_e147.yyyy * _e151);
    let _e155 = r0_;
    let _e159 = c[1];
    let _e161 = r1_;
    r0_ = ((_e155.xxxx * _e159) + _e161);
    let _e166 = r0_;
    let _e169 = c[4];
    r0_ = (_e166 + _e169);
    let _e174 = c[5];
    let _e177 = r0_;
    let _e181 = r0_;
    o0_.x = ((_e174.xxxx * -(_e177.wwww)) + _e181.xxxx).x;
    let _e190 = c[5];
    let _e193 = r0_;
    let _e196 = r0_;
    o0_.y = ((_e190.yyyy * _e193.wwww) + _e196.yyyy).y;
    let _e204 = r0_;
    o0_.z = _e204.z;
    o0_.w = _e204.w;
    let _e211 = v1_;
    o1_.w = _e211.wwww.w;
    let _e223 = v2_;
    o2_ = (vec4<f32>(2.2f, 1f, 0f, 0f).yyzz * _e223.xyxx);
    let _e228 = o0_;
    let _e230 = o1_;
    let _e232 = o2_;
    return Output(_e228, _e230, _e232);
}
