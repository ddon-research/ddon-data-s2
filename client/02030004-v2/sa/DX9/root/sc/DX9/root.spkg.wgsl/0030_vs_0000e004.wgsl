struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_ = ((_e3.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e22 = c[6];
    let _e24 = r0_;
    r1_.x = vec4(dot(_e22, _e24)).x;
    let _e31 = r1_;
    let _e35 = c[2];
    r1_ = (_e31.xxxx * _e35);
    let _e40 = c[5];
    let _e42 = r0_;
    r2_.x = vec4(dot(_e40, _e42)).x;
    let _e50 = c[7];
    let _e52 = r0_;
    r0_.x = vec4(dot(_e50, _e52)).x;
    let _e59 = r2_;
    let _e63 = c[1];
    let _e65 = r1_;
    r1_ = ((_e59.xxxx * _e63) + _e65);
    let _e70 = r0_;
    let _e74 = c[3];
    let _e76 = r1_;
    r0_ = ((_e70.xxxx * _e74) + _e76);
    let _e81 = r0_;
    let _e84 = c[4];
    r0_ = (_e81 + _e84);
    let _e89 = c[9];
    let _e92 = r0_;
    let _e96 = r0_;
    o0_.x = ((_e89.xxxx * -(_e92.wwww)) + _e96.xxxx).x;
    let _e105 = c[9];
    let _e108 = r0_;
    let _e111 = r0_;
    o0_.y = ((_e105.yyyy * _e108.wwww) + _e111.yyyy).y;
    let _e119 = r0_;
    let _e123 = c[8];
    o0_.z = (_e119.zzzz + _e123.zzzz).z;
    let _e130 = r0_;
    o0_.w = _e130.wwww.w;
    let _e136 = r0_;
    let _e137 = _e136.zwzw;
    o1_.x = _e137.x;
    o1_.y = _e137.y;
    let _e144 = o0_;
    let _e146 = o1_;
    return Output(_e144, _e146);
}
