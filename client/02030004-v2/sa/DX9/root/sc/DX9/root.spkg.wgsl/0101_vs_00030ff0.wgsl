struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o4_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o3_: vec4<f32>;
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
    o4_.x = vec4(dot(_e29.xyz, _e32.xyww.xyz)).x;
    let _e42 = r0_;
    let _e45 = c[9];
    o4_.y = vec4(dot(_e42.xyz, _e45.xyww.xyz)).y;
    let _e55 = v0_;
    r0_ = ((_e55.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e74 = c[6];
    let _e76 = r0_;
    r1_.y = vec4(dot(_e74, _e76)).y;
    let _e83 = r1_;
    let _e87 = c[2];
    r2_ = (_e83.yyyy * _e87);
    let _e92 = c[5];
    let _e94 = r0_;
    r1_.x = vec4(dot(_e92, _e94)).x;
    let _e102 = c[7];
    let _e104 = r0_;
    r1_.z = vec4(dot(_e102, _e104)).z;
    let _e111 = r1_;
    let _e115 = c[1];
    let _e117 = r2_;
    r0_ = ((_e111.xxxx * _e115) + _e117);
    let _e122 = r1_;
    o3_.x = _e122.x;
    o3_.y = _e122.y;
    o3_.z = _e122.z;
    let _e131 = r1_;
    let _e135 = c[3];
    let _e137 = r0_;
    r0_ = ((_e131.zzzz * _e135) + _e137);
    let _e142 = r0_;
    let _e145 = c[4];
    r0_ = (_e142 + _e145);
    let _e150 = c[10];
    let _e153 = r0_;
    let _e157 = r0_;
    o0_.x = ((_e150.xxxx * -(_e153.wwww)) + _e157.xxxx).x;
    let _e166 = c[10];
    let _e169 = r0_;
    let _e172 = r0_;
    o0_.y = ((_e166.yyyy * _e169.wwww) + _e172.yyyy).y;
    let _e180 = r0_;
    o0_.z = _e180.z;
    o0_.w = _e180.w;
    let _e187 = r0_;
    let _e188 = _e187.zwzw;
    o1_.x = _e188.x;
    o1_.y = _e188.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    o3_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e211 = v1_;
    let _e212 = _e211.xyxy;
    o4_.z = _e212.z;
    o4_.w = _e212.w;
    let _e219 = o0_;
    let _e221 = o1_;
    let _e223 = o2_;
    let _e225 = o3_;
    let _e227 = o4_;
    return Output(_e219, _e221, _e223, _e225, _e227);
}
