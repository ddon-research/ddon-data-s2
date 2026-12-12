struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_ = ((_e3.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e22 = c[5];
    let _e24 = r0_;
    r1_.x = vec4(dot(_e22, _e24)).x;
    let _e32 = c[6];
    let _e34 = r0_;
    r1_.y = vec4(dot(_e32, _e34)).y;
    let _e42 = c[7];
    let _e44 = r0_;
    r1_.z = vec4(dot(_e42, _e44)).z;
    let _e51 = r1_;
    let _e54 = c[9];
    let _e56 = (_e51 + -(_e54));
    o1_.x = _e56.x;
    o1_.y = _e56.y;
    o1_.z = _e56.z;
    let _e65 = r1_;
    let _e69 = c[2];
    r0_ = (_e65.yyyy * _e69);
    let _e73 = r1_;
    let _e77 = c[1];
    let _e79 = r0_;
    r0_ = ((_e73.xxxx * _e77) + _e79);
    let _e84 = r1_;
    let _e88 = c[3];
    let _e90 = r0_;
    r0_ = ((_e84.zzzz * _e88) + _e90);
    let _e95 = r0_;
    let _e98 = c[4];
    r0_ = (_e95 + _e98);
    let _e103 = c[8];
    let _e106 = r0_;
    let _e110 = r0_;
    o0_.x = ((_e103.xxxx * -(_e106.wwww)) + _e110.xxxx).x;
    let _e119 = c[8];
    let _e122 = r0_;
    let _e125 = r0_;
    o0_.y = ((_e119.yyyy * _e122.wwww) + _e125.yyyy).y;
    let _e133 = r0_;
    o0_.z = _e133.z;
    o0_.w = _e133.w;
    o1_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e149 = o0_;
    let _e151 = o1_;
    return Output(_e149, _e151);
}
