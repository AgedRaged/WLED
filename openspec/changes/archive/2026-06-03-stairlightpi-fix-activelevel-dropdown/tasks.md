## 1. Fix ActiveLevel Dropdown

- [x] 1.1 Replace faulty `addDropdown('TopTriggerActiveLevel','LOW;0,HIGH;1')` with `dd=addDropdown(ux,'Trigger:TopTriggerActiveLevel'); addOption(dd,'LOW',0); addOption(dd,'HIGH',1);`
- [x] 1.2 Replace faulty `addDropdown('BottomTriggerActiveLevel','LOW;0,HIGH;1')` with `dd=addDropdown(ux,'Trigger:BottomTriggerActiveLevel'); addOption(dd,'LOW',0); addOption(dd,'HIGH',1);`

## 2. Build and Verify

- [x] 2.1 Run `npm run build`
- [x] 2.2 Run `npm test`
- [x] 2.3 Run `pio run -e esp32dev_ABC_v41`
