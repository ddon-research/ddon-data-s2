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
    let _e55 = v0_;
    r0_ = ((_e55.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e74 = c[6];
    let _e76 = r0_;
    r1_.x = vec4(dot(_e74, _e76)).x;
    let _e83 = r1_;
    let _e87 = c[2];
    r1_ = (_e83.xxxx * _e87);
    let _e92 = c[5];
    let _e94 = r0_;
    r2_.x = vec4(dot(_e92, _e94)).x;
    let _e102 = c[7];
    let _e104 = r0_;
    r0_.x = vec4(dot(_e102, _e104)).x;
    let _e111 = r2_;
    let _e115 = c[1];
    let _e117 = r1_;
    r1_ = ((_e111.xxxx * _e115) + _e117);
    let _e122 = r0_;
    let _e126 = c[3];
    let _e128 = r1_;
    r0_ = ((_e122.xxxx * _e126) + _e128);
    let _e133 = r0_;
    let _e136 = c[4];
    r0_ = (_e133 + _e136);
    let _e141 = c[11];
    let _e144 = r0_;
    let _e148 = r0_;
    o0_.x = ((_e141.xxxx * -(_e144.wwww)) + _e148.xxxx).x;
    let _e157 = c[11];
    let _e160 = r0_;
    let _e163 = r0_;
    o0_.y = ((_e157.yyyy * _e160.wwww) + _e163.yyyy).y;
    let _e171 = r0_;
    let _e175 = c[10];
    o0_.z = (_e171.zzzz + _e175.zzzz).z;
    let _e182 = r0_;
    o0_.w = _e182.wwww.w;
    let _e188 = r0_;
    let _e189 = _e188.zwzw;
    o1_.x = _e189.x;
    o1_.y = _e189.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    let _e203 = v1_;
    let _e204 = _e203.xyxy;
    o3_.z = _e204.z;
    o3_.w = _e204.w;
    let _e211 = o0_;
    let _e213 = o1_;
    let _e215 = o2_;
    let _e217 = o3_;
    return Output(_e211, _e213, _e215, _e217);
}
