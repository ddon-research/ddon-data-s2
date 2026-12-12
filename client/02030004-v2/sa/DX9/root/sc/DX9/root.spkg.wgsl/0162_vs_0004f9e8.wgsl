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
    let _e74 = c[5];
    let _e76 = r0_;
    r1_.x = vec4(dot(_e74, _e76)).x;
    let _e84 = c[6];
    let _e86 = r0_;
    r1_.y = vec4(dot(_e84, _e86)).y;
    let _e94 = c[7];
    let _e96 = r0_;
    r1_.z = vec4(dot(_e94, _e96)).z;
    let _e104 = c[11];
    r0_.y = _e104.y;
    r0_.z = _e104.z;
    r0_.w = _e104.w;
    let _e113 = r0_;
    let _e117 = c[12];
    let _e120 = r1_;
    let _e122 = ((_e113.yzww * _e117.xxxx) + _e120);
    r0_.x = _e122.x;
    r0_.y = _e122.y;
    r0_.z = _e122.z;
    let _e131 = r0_;
    let _e135 = c[2];
    r1_ = (_e131.yyyy * _e135);
    let _e139 = r0_;
    let _e143 = c[1];
    let _e145 = r1_;
    r1_ = ((_e139.xxxx * _e143) + _e145);
    let _e150 = r0_;
    let _e154 = c[3];
    let _e156 = r1_;
    r1_ = ((_e150.zzzz * _e154) + _e156);
    let _e161 = r0_;
    o3_.x = _e161.x;
    o3_.y = _e161.y;
    o3_.z = _e161.z;
    let _e170 = r1_;
    let _e173 = c[4];
    r0_ = (_e170 + _e173);
    let _e178 = c[10];
    let _e181 = r0_;
    let _e185 = r0_;
    o0_.x = ((_e178.xxxx * -(_e181.wwww)) + _e185.xxxx).x;
    let _e194 = c[10];
    let _e197 = r0_;
    let _e200 = r0_;
    o0_.y = ((_e194.yyyy * _e197.wwww) + _e200.yyyy).y;
    let _e208 = r0_;
    o0_.z = _e208.z;
    o0_.w = _e208.w;
    let _e215 = r0_;
    let _e216 = _e215.zwzw;
    o1_.x = _e216.x;
    o1_.y = _e216.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    o3_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e239 = v1_;
    let _e240 = _e239.xyxy;
    o4_.z = _e240.z;
    o4_.w = _e240.w;
    let _e247 = o0_;
    let _e249 = o1_;
    let _e251 = o2_;
    let _e253 = o3_;
    let _e255 = o4_;
    return Output(_e247, _e249, _e251, _e253, _e255);
}
