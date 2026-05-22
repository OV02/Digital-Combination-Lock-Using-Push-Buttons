#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

#define GREEN_LED PB5
#define RED_LED   PB4

int main(void)
{
    int password[4] = {1, 2, 3, 4};
    int entered[4];
    int index = 0;

    DDRB |= (1 << GREEN_LED) | (1 << RED_LED);

    DDRD &= ~((1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5));
    PORTD |= (1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5);

    while (1)
    {
        if (!(PIND & (1 << PD2)))
        {
            entered[index++] = 1;
            while (!(PIND & (1 << PD2)));
            _delay_ms(50);
        }

        else if (!(PIND & (1 << PD3)))
        {
            entered[index++] = 2;
            while (!(PIND & (1 << PD3)));
            _delay_ms(50);
        }

        else if (!(PIND & (1 << PD4)))
        {
            entered[index++] = 3;
            while (!(PIND & (1 << PD4)));
            _delay_ms(50);
        }

        else if (!(PIND & (1 << PD5)))
        {
            entered[index++] = 4;
            while (!(PIND & (1 << PD5)));
            _delay_ms(50);
        }

        if (index == 4)
        {
            if (entered[0] == password[0] &&
                entered[1] == password[1] &&
                entered[2] == password[2] &&
                entered[3] == password[3])
            {
                PORTB |= (1 << GREEN_LED);
                _delay_ms(2000);
                PORTB &= ~(1 << GREEN_LED);
            }
            else
            {
                PORTB |= (1 << RED_LED);
                _delay_ms(2000);
                PORTB &= ~(1 << RED_LED);
            }

            index = 0;
        }
    }
}