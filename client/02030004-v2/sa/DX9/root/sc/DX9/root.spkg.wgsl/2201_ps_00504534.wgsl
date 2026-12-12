struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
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
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e18 = c[4];
    let _e20 = abs(_e18.yzzw);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r1_.x = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx.x;
    let _e37 = c[4];
    let _e40 = r1_;
    if (_e37.yyyy.x == _e40.xxxx.x) {
        let _e46 = vPos;
        let _e61 = ((_e46.xxyx * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xyyx) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xzzy);
        r1_.y = _e61.y;
        r1_.z = _e61.z;
        r1_.w = _e61.w;
        let _e70 = v2_;
        r2_.x = _e70.x;
        r2_.y = _e70.y;
        r2_.z = _e70.z;
        let _e79 = v3_;
        r3_.x = _e79.x;
        r3_.y = _e79.y;
        let _e86 = v1_;
        r3_.z = _e86.wwww.z;
    } else {
        let _e96 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r1_.y = _e96.y;
        r1_.z = _e96.z;
        r1_.w = _e96.w;
        let _e109 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r2_.x = _e109.x;
        r2_.y = _e109.y;
        r2_.z = _e109.z;
        let _e122 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r3_.x = _e122.x;
        r3_.y = _e122.y;
        r3_.z = _e122.z;
    }
    let _e131 = vPos;
    let _e146 = ((_e131.xyxw * vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyxw) + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).zzyw);
    r4_.x = _e146.x;
    r4_.y = _e146.y;
    r4_.z = _e146.z;
    let _e155 = r0_;
    let _e159 = r1_;
    let _e162 = r4_;
    let _e167 = select(_e162.xyzz, _e159.yzzw, (-(_e155.xxxx) >= vec4(0f)));
    r4_.x = _e167.x;
    r4_.y = _e167.y;
    r4_.w = _e167.w;
    let _e176 = r0_;
    let _e180 = r2_;
    let _e183 = v2_;
    let _e188 = select(_e183.xxyz, _e180.xxyz, (-(_e176.xxxx) >= vec4(0f)));
    r1_.y = _e188.y;
    r1_.z = _e188.z;
    r1_.w = _e188.w;
    let _e197 = v3_;
    r2_.x = _e197.x;
    r2_.y = _e197.y;
    let _e204 = v1_;
    r2_.z = _e204.wwww.z;
    let _e210 = r0_;
    let _e214 = r3_;
    let _e217 = r2_;
    let _e222 = select(_e217.xyyz, _e214.xyyz, (-(_e210.xxxx) >= vec4(0f)));
    r0_.x = _e222.x;
    r0_.z = _e222.z;
    r0_.w = _e222.w;
    let _e231 = r0_;
    let _e232 = _e231.xzzw;
    let _e237 = textureSample(t0_, s0_, _e232.xy);
    r2_ = _e237;
    let _e240 = r0_;
    let _e243 = r2_;
    r0_.x = (_e240.wwww * _e243.wwww).x;
    let _e250 = r0_;
    let _e254 = c[3];
    r4_.z = (_e250.xxxx * _e254.wwww).z;
    let _e262 = c[4];
    let _e265 = r1_;
    if (_e262.zzzz.x == _e265.xxxx.x) {
        let _e271 = r4_;
        r2_ = _e271;
        let _e274 = r1_;
        let _e275 = _e274.yyzw;
        r0_.x = _e275.x;
        r0_.z = _e275.z;
        r0_.w = _e275.w;
    } else {
        r2_ = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        let _e295 = vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx;
        r0_.x = _e295.x;
        r0_.z = _e295.z;
        r0_.w = _e295.w;
    }
    let _e304 = r0_;
    let _e308 = r2_;
    let _e310 = r4_;
    r2_ = select(_e310, _e308, (-(_e304.yyyy) >= vec4(0f)));
    let _e317 = r0_;
    let _e321 = r0_;
    let _e324 = r1_;
    let _e329 = select(_e324.yzww, _e321.xzww, (-(_e317.yyyy) >= vec4(0f)));
    r0_.x = _e329.x;
    r0_.y = _e329.y;
    r0_.z = _e329.z;
    let _e338 = r0_;
    let _e341 = c[7];
    let _e343 = (_e338 * _e341.yyyy);
    r0_.x = _e343.x;
    r0_.y = _e343.y;
    r0_.z = _e343.z;
    let _e353 = c[6];
    r1_.x = _e353.x;
    r1_.y = _e353.y;
    r1_.z = _e353.z;
    let _e362 = r1_;
    let _e365 = c[7];
    let _e368 = r0_;
    let _e370 = ((_e362 * _e365.xxxx) + _e368);
    r0_.x = _e370.x;
    r0_.y = _e370.y;
    r0_.z = _e370.z;
    let _e379 = r0_;
    let _e382 = c[6];
    let _e384 = (_e379 + -(_e382));
    r0_.x = _e384.x;
    r0_.y = _e384.y;
    r0_.z = _e384.z;
    let _e393 = r0_;
    let _e396 = c[5];
    r0_ = vec4(dot(_e393.xyz, _e396.xyz));
    let _e403 = r0_;
    if ((((_e403.x < 0f) || (_e403.y < 0f)) || (_e403.z < 0f)) || (_e403.w < 0f)) {
        discard;
    }
    let _e417 = r2_;
    let _e422 = c[1];
    r0_.x = (-(_e417.zzzz) + _e422.xxxx).x;
    let _e429 = r0_;
    r0_ = select(-(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).xxxx), -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy), (_e429.xxxx >= vec4(0f)));
    let _e451 = r0_;
    if ((((_e451.x < 0f) || (_e451.y < 0f)) || (_e451.z < 0f)) || (_e451.w < 0f)) {
        discard;
    }
    let _e465 = r2_;
    let _e469 = c[2];
    r0_.x = (_e465.zzzz * _e469.xxxx).x;
    let _e476 = r2_;
    let _e480 = c[8];
    let _e482 = (_e476.xxyw * _e480.xxyw);
    r0_.y = _e482.y;
    r0_.z = _e482.z;
    let _e489 = r0_;
    let _e490 = _e489.yzzw;
    let _e495 = textureSample(t1_, s1_, _e490.xy);
    r1_ = _e495;
    let _e498 = r0_;
    let _e501 = r2_;
    let _e504 = r1_;
    r0_.x = ((_e498.xxxx * _e501.wwww) + -(_e504.xxxx)).x;
    let _e513 = r0_;
    let _e517 = c[8];
    r0_.x = (_e513.xxxx + -(_e517.zzzz)).x;
    let _e525 = r0_;
    r0_ = (_e525.xxxx + vec4<f32>(0f, 1f, 0.5f, 0.003921569f).yyyy);
    let _e536 = r0_;
    if ((((_e536.x < 0f) || (_e536.y < 0f)) || (_e536.z < 0f)) || (_e536.w < 0f)) {
        discard;
    }
    let _e550 = v0_;
    r0_.x = vec4((1f / _e550.yyyy.w)).x;
    let _e560 = r0_;
    let _e563 = v0_;
    r0_.x = (_e560.xxxx * _e563.xxxx).x;
    let _e570 = r0_;
    let _e577 = (_e570.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e577.x;
    r0_.y = _e577.y;
    r0_.z = _e577.z;
    let _e586 = r0_;
    let _e587 = fract(_e586);
    r0_.x = _e587.x;
    r0_.y = _e587.y;
    r0_.z = _e587.z;
    let _e596 = r0_;
    let _e606 = r0_;
    let _e608 = ((_e596.yzzw * -(vec4<f32>(0f, 1f, 0.5f, 0.003921569f).wwxw)) + _e606);
    oC0_.x = _e608.x;
    oC0_.y = _e608.y;
    oC0_.z = _e608.z;
    let _e618 = c[1];
    oC0_.w = _e618.yyyy.w;
    let _e624 = oC0_;
    return Output(_e624);
}
