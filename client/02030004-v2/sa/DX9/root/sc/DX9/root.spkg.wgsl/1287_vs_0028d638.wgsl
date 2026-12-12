struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o3_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e20 = ((_e5.xyxw * vec4<f32>(1f, 0f, 0f, 0f).xxyw) + vec4<f32>(1f, 0f, 0f, 0f).yyxw);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r0_.z = _e20.z;
    let _e29 = r0_;
    let _e32 = c[8];
    o3_.x = vec4(dot(_e29.xyz, _e32.xyww.xyz)).x;
    let _e42 = r0_;
    let _e45 = c[9];
    o3_.y = vec4(dot(_e42.xyz, _e45.xyww.xyz)).y;
    let _e55 = r0_;
    let _e58 = c[10];
    o3_.z = vec4(dot(_e55.xyz, _e58.xyww.xyz)).z;
    let _e68 = r0_;
    let _e71 = c[11];
    o3_.w = vec4(dot(_e68.xyz, _e71.xyww.xyz)).w;
    let _e81 = v0_;
    r0_ = ((_e81.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e100 = c[6];
    let _e102 = r0_;
    r1_.x = vec4(dot(_e100, _e102)).x;
    let _e109 = r1_;
    let _e113 = c[2];
    r1_ = (_e109.xxxx * _e113);
    let _e118 = c[5];
    let _e120 = r0_;
    r2_.x = vec4(dot(_e118, _e120)).x;
    let _e128 = c[7];
    let _e130 = r0_;
    r0_.x = vec4(dot(_e128, _e130)).x;
    let _e137 = r2_;
    let _e141 = c[1];
    let _e143 = r1_;
    r1_ = ((_e137.xxxx * _e141) + _e143);
    let _e148 = r0_;
    let _e152 = c[3];
    let _e154 = r1_;
    r0_ = ((_e148.xxxx * _e152) + _e154);
    let _e159 = r0_;
    let _e162 = c[4];
    r0_ = (_e159 + _e162);
    let _e167 = c[13];
    let _e170 = r0_;
    let _e174 = r0_;
    o0_.x = ((_e167.xxxx * -(_e170.wwww)) + _e174.xxxx).x;
    let _e183 = c[13];
    let _e186 = r0_;
    let _e189 = r0_;
    o0_.y = ((_e183.yyyy * _e186.wwww) + _e189.yyyy).y;
    let _e197 = r0_;
    let _e201 = c[12];
    o0_.z = (_e197.zzzz + _e201.zzzz).z;
    let _e208 = r0_;
    o0_.w = _e208.wwww.w;
    let _e214 = r0_;
    let _e215 = _e214.zwzw;
    o1_.x = _e215.x;
    o1_.y = _e215.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    let _e229 = o0_;
    let _e231 = o1_;
    let _e233 = o2_;
    let _e235 = o3_;
    return Output(_e229, _e231, _e233, _e235);
}
