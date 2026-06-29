package com.diachenko.quad_drone_server;

import org.springframework.web.bind.annotation.*;


@RestController
@RequestMapping("/discovery")
public class IpDiscovery {

    @GetMapping("/esp/{ip}")
    public void saveEsp(@PathVariable String ip) {
        System.out.println("ip: " + ip);
    }

    @GetMapping("/esp-cam/{ip}")
    public void saveEspCAm(@RequestParam String ip) {
        System.out.println("ip: " + ip);
    }
}
