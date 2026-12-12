struct Output {
    @location(0) out_8_0_: vec4<f32>,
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
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e10 = c[3];
    let _e12 = abs(_e10.yzzw);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    r1_.x = vec4<f32>(0f, -1f, -0f, 0.003921569f).xxxx.x;
    let _e29 = c[3];
    let _e32 = r1_;
    if (_e29.yyyy.x == _e32.xxxx.x) {
        let _e38 = v2_;
        let _e39 = _e38.xxyz;
        r1_.y = _e39.y;
        r1_.z = _e39.z;
        r1_.w = _e39.w;
        let _e48 = v3_;
        r2_.x = _e48.x;
        r2_.y = _e48.y;
        let _e55 = v1_;
        r2_.z = _e55.wwww.z;
    } else {
        let _e65 = vec4<f32>(0f, -1f, -0f, 0.003921569f).xxxx;
        r1_.y = _e65.y;
        r1_.z = _e65.z;
        r1_.w = _e65.w;
        let _e78 = vec4<f32>(0f, -1f, -0f, 0.003921569f).xxxx;
        r2_.x = _e78.x;
        r2_.y = _e78.y;
        r2_.z = _e78.z;
    }
    let _e87 = r0_;
    let _e91 = r1_;
    let _e94 = v2_;
    let _e98 = select(_e94, _e91.yzww, (-(_e87.xxxx) >= vec4(0f)));
    r3_.x = _e98.x;
    r3_.y = _e98.y;
    r3_.z = _e98.z;
    let _e107 = v3_;
    r4_.x = _e107.x;
    r4_.y = _e107.y;
    let _e114 = v1_;
    r4_.z = _e114.wwww.z;
    let _e120 = r0_;
    let _e124 = r2_;
    let _e127 = r4_;
    let _e132 = select(_e127.xyyz, _e124.xyyz, (-(_e120.xxxx) >= vec4(0f)));
    r0_.x = _e132.x;
    r0_.z = _e132.z;
    r0_.w = _e132.w;
    let _e141 = r0_;
    let _e142 = _e141.xzzw;
    let _e147 = textureSample(t0_, s0_, _e142.xy);
    r2_ = _e147;
    let _e150 = r0_;
    let _e151 = _e150.xzzw;
    let _e156 = textureSample(t1_, s1_, _e151.xy);
    r4_ = _e156;
    let _e159 = r4_;
    let _e163 = c[4];
    r4_ = (_e159.yyyy + -(_e163.wwww));
    let _e169 = r4_;
    if ((((_e169.x < 0f) || (_e169.y < 0f)) || (_e169.z < 0f)) || (_e169.w < 0f)) {
        discard;
    }
    let _e183 = r0_;
    let _e186 = r2_;
    r0_.x = (_e183.wwww * _e186.wwww).x;
    let _e193 = r0_;
    let _e197 = c[2];
    r3_.w = (_e193.xxxx * _e197.wwww).w;
    let _e205 = c[3];
    let _e208 = r1_;
    if (_e205.zzzz.x == _e208.xxxx.x) {
        let _e214 = r3_;
        r1_ = _e214;
    } else {
        r1_ = vec4<f32>(0f, -1f, -0f, 0.003921569f).xxxx;
    }
    let _e224 = r0_;
    let _e228 = r1_;
    let _e230 = r3_;
    r0_ = select(_e230, _e228, (-(_e224.yyyy) >= vec4(0f)));
    let _e237 = r0_;
    let _e240 = c[7];
    let _e242 = (_e237 * _e240.yyyy);
    r0_.x = _e242.x;
    r0_.y = _e242.y;
    r0_.z = _e242.z;
    let _e252 = c[6];
    r1_.x = _e252.x;
    r1_.y = _e252.y;
    r1_.z = _e252.z;
    let _e261 = r1_;
    let _e264 = c[7];
    let _e267 = r0_;
    let _e269 = ((_e261 * _e264.xxxx) + _e267);
    r0_.x = _e269.x;
    r0_.y = _e269.y;
    r0_.z = _e269.z;
    let _e278 = r0_;
    let _e281 = c[6];
    let _e283 = (_e278 + -(_e281));
    r0_.x = _e283.x;
    r0_.y = _e283.y;
    r0_.z = _e283.z;
    let _e292 = r0_;
    let _e295 = c[5];
    r1_ = vec4(dot(_e292.xyz, _e295.xyz));
    let _e302 = r1_;
    if ((((_e302.x < 0f) || (_e302.y < 0f)) || (_e302.z < 0f)) || (_e302.w < 0f)) {
        discard;
    }
    let _e316 = r0_;
    let _e321 = c[1];
    r0_.x = (-(_e316.wwww) + _e321.xxxx).x;
    let _e328 = r0_;
    r0_ = select(vec4<f32>(0f, -1f, -0f, 0.003921569f).zzzz, vec4<f32>(0f, -1f, -0f, 0.003921569f).yyyy, (_e328.xxxx >= vec4(0f)));
    let _e348 = r0_;
    if ((((_e348.x < 0f) || (_e348.y < 0f)) || (_e348.z < 0f)) || (_e348.w < 0f)) {
        discard;
    }
    let _e362 = v0_;
    r0_.x = vec4((1f / _e362.yyyy.w)).x;
    let _e372 = r0_;
    let _e375 = v0_;
    r0_.x = (_e372.xxxx * _e375.xxxx).x;
    let _e382 = r0_;
    let _e389 = (_e382.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e389.x;
    r0_.y = _e389.y;
    r0_.z = _e389.z;
    let _e398 = r0_;
    let _e399 = fract(_e398);
    r0_.x = _e399.x;
    r0_.y = _e399.y;
    r0_.z = _e399.z;
    let _e408 = r0_;
    let _e418 = r0_;
    let _e420 = ((_e408.yzzw * -(vec4<f32>(0f, -1f, -0f, 0.003921569f).wwxw)) + _e418);
    oC0_.x = _e420.x;
    oC0_.y = _e420.y;
    oC0_.z = _e420.z;
    let _e430 = c[1];
    oC0_.w = _e430.yyyy.w;
    let _e436 = oC0_;
    return Output(_e436);
}
