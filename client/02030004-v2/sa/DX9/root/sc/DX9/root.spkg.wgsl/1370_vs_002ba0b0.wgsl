struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e10 = c[1];
    r0_.x = _e10.wwww.x;
    let _e17 = c[2];
    r0_.y = _e17.wwww.y;
    let _e24 = c[3];
    r0_.z = _e24.wwww.z;
    let _e31 = c[4];
    r0_.w = _e31.wwww.w;
    let _e37 = v0_;
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    r1_.z = _e37.z;
    let _e47 = c[7];
    let _e49 = v3_;
    let _e53 = r1_;
    let _e55 = ((_e47 * -(_e49.xxxx)) + _e53);
    r1_.x = _e55.x;
    r1_.y = _e55.y;
    r1_.z = _e55.z;
    r1_.w = vec4<f32>(32768f, 1f, 0.0000390625f, 0f).yyyy.w;
    let _e73 = r1_;
    let _e75 = r0_;
    r0_.x = vec4(dot(_e73, _e75)).x;
    let _e82 = r0_;
    r0_.x = vec4((1f / _e82.xxxx.w)).x;
    let _e93 = c[2];
    let _e96 = v0_;
    let _e98 = (_e93.xxyw * _e96.yyyy);
    r0_.y = _e98.y;
    r0_.z = _e98.z;
    r0_.w = _e98.w;
    let _e107 = v0_;
    let _e111 = c[1];
    let _e114 = r0_;
    let _e116 = ((_e107.xxxx * _e111.xxyw) + _e114);
    r0_.y = _e116.y;
    r0_.z = _e116.z;
    r0_.w = _e116.w;
    let _e125 = v0_;
    let _e129 = c[3];
    let _e132 = r0_;
    let _e134 = ((_e125.zzzz * _e129.xxyw) + _e132);
    r0_.y = _e134.y;
    r0_.z = _e134.z;
    r0_.w = _e134.w;
    let _e143 = r0_;
    let _e146 = c[4];
    let _e148 = (_e143 + _e146.xxyw);
    r0_.y = _e148.y;
    r0_.z = _e148.z;
    r0_.w = _e148.w;
    let _e157 = r0_;
    let _e161 = c[1];
    r2_.x = (_e157.wwww * _e161.zzzz).x;
    let _e168 = r0_;
    let _e172 = c[2];
    r2_.y = (_e168.wwww * _e172.zzzz).y;
    let _e179 = r0_;
    let _e183 = c[3];
    r2_.z = (_e179.wwww * _e183.zzzz).z;
    let _e190 = r0_;
    let _e194 = c[4];
    r2_.w = (_e190.wwww * _e194.zzzz).w;
    let _e201 = r0_;
    let _e204 = r2_;
    r2_ = (_e201.xxxx * _e204);
    let _e208 = r1_;
    let _e210 = r2_;
    o0_.z = vec4(dot(_e208, _e210)).z;
    let _e223 = v3_;
    r0_.x = (vec4<f32>(32768f, 1f, 0.0000390625f, 0f).xxxx + _e223.yyyy).x;
    let _e230 = r0_;
    let _e234 = c[9];
    r0_.x = (_e230.xxxx * _e234.zzzz).x;
    let _e241 = r0_;
    o2_.w = (_e241.xxxx * vec4<f32>(32768f, 1f, 0.0000390625f, 0f).zzzz).w;
    let _e255 = c[8];
    let _e258 = r0_;
    let _e262 = r0_;
    o0_.x = ((_e255.xxxx * -(_e258.wwww)) + _e262.yyyy).x;
    let _e271 = c[8];
    let _e274 = r0_;
    let _e277 = r0_;
    o0_.y = ((_e271.yyyy * _e274.wwww) + _e277.zzzz).y;
    let _e285 = r0_;
    o0_.w = _e285.wwww.w;
    let _e291 = v1_;
    o1_ = _e291;
    let _e298 = vec4<f32>(32768f, 1f, 0.0000390625f, 0f).ywww;
    o2_.x = _e298.x;
    o2_.y = _e298.y;
    o2_.z = _e298.z;
    let _e313 = v0_;
    o3_ = (vec4<f32>(32768f, 1f, 0.0000390625f, 0f).yyyw * _e313.xyzx);
    let _e324 = v2_;
    o4_ = (vec4<f32>(0.00024414063f, 0f, 0f, 0f).xxyy * _e324.xyxx);
    let _e329 = o0_;
    let _e331 = o1_;
    let _e333 = o2_;
    let _e335 = o3_;
    let _e337 = o4_;
    return Output(_e329, _e331, _e333, _e335, _e337);
}
